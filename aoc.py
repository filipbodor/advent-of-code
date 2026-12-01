#!/usr/bin/env python3
"""Scaffold, fetch, and run Advent of Code puzzles."""

import argparse
from datetime import datetime, timedelta, timezone
import fcntl
import http.client
import math
import os
from pathlib import Path
import re
import shlex
import subprocess
import sys
import tempfile
import time

from tools import launch_agent

ROOT = Path(__file__).resolve().parent
HOST = "adventofcode.com"
REPO_URL = "https://github.com/filipbodor/advent-of-code"
EST = timezone(timedelta(hours=-5), "EST")
REQUEST_INTERVAL = 15 * 60
SOLVER_FILES = {"cpp": "solve.cpp", "python": "solve.py"}


def state_directory():
    default = Path.home() / ".local" / "state"
    if sys.platform == "darwin":
        default = Path.home() / "Library" / "Application Support"
    return Path(os.environ.get("XDG_STATE_HOME") or default) / "advent-of-code"


def puzzle_date(year, day, now):
    if (year is None) != (day is None):
        raise ValueError("Provide both YEAR and DAY, or omit both for today.")
    if year is None:
        if now.month != 12 or now.day > days_in_year(now.year):
            raise ValueError("Today's date is outside the event. Provide YEAR and DAY.")
        return now.year, now.day
    if not 2015 <= year <= 9999 or not 1 <= day <= days_in_year(year):
        raise ValueError("Choose a puzzle day from 2015 onward (25 days through 2024, 12 since 2025).")
    return year, day


def days_in_year(year):
    return 25 if year <= 2024 else 12


def session_cookie(*, scheduled=False):
    token = "" if scheduled else os.environ.get("AOC_SESSION", "").strip()
    if not token and sys.platform == "darwin":
        token = subprocess.run(
            ["/usr/bin/security", "find-generic-password",
             "-s", HOST, "-a", "advent-of-code", "-w"],
            stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True,
            check=False,
        ).stdout.strip()
    if not re.fullmatch(r"[a-zA-Z0-9]+", token):
        if scheduled:
            raise ValueError("Save your AoC session cookie in Keychain before scheduling. See the README.")
        raise ValueError("Set a valid AoC session cookie in Keychain or AOC_SESSION. See the README.")
    return token


def contact_details(*, scheduled=False):
    contact = "" if scheduled else os.environ.get("AOC_CONTACT", "").strip()
    if not contact:
        contact = subprocess.run(
            ["git", "config", "--local", "--get", "aoc.contact"],
            cwd=ROOT, capture_output=True, text=True, check=False,
        ).stdout.strip()
    if not re.fullmatch(r"[!-~]+", contact):
        raise ValueError("Set an email or contact URL with git config --local aoc.contact. See the README.")
    return contact


def request_input(year, day, token, contact):
    # A direct HTTPS request also keeps the cookie from following redirects.
    connection = http.client.HTTPSConnection(HOST, timeout=30)
    try:
        connection.request("GET", f"/{year}/day/{day}/input", headers={
            "Cookie": f"session={token}",
            "User-Agent": f"{REPO_URL} (contact: {contact})",
        })
        response = connection.getresponse()
        if response.status in (400, 401, 403) or 300 <= response.status < 400:
            raise ValueError(f"AoC returned HTTP {response.status}. Check your session cookie.")
        if response.status != 200:
            raise ValueError(f"AoC returned HTTP {response.status} for {year} day {day}.")
        data = response.read(10_000_001)
        if response.headers.get_content_type() != "text/plain" or not data.strip() or len(data) > 10_000_000:
            raise ValueError("AoC returned an unexpected input response.")
        return data
    finally:
        connection.close()


def fetch_input(destination, year, day, now):
    if destination.is_file():
        return
    unlock = datetime(year, 12, day, tzinfo=EST)
    if now < unlock:
        raise ValueError(f"{year} day {day} unlocks at {unlock:%Y-%m-%d %H:%M %Z}.")

    token, contact = session_cookie(), contact_details()
    state = state_directory()
    state.mkdir(parents=True, mode=0o700, exist_ok=True)
    with (state / "requests.lock").open("a+") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        if destination.is_file():
            return
        lock.seek(0)
        last_request = float(lock.read() or "0")
        request_time = time.time()
        remaining = math.ceil(last_request + REQUEST_INTERVAL - request_time)
        if remaining > 0:
            raise ValueError(f"Wait {remaining} seconds before the next Advent of Code download.")

        # Record failed requests too, so repeated invocations cannot hammer the site.
        lock.seek(0)
        lock.truncate()
        lock.write(str(request_time))
        lock.flush()
        data = request_input(year, day, token, contact)
        destination.parent.mkdir(parents=True, exist_ok=True)
        with tempfile.NamedTemporaryFile(dir=destination.parent, delete=False) as pending:
            temporary_path = Path(pending.name)
            try:
                pending.write(data)
                pending.close()
                temporary_path.replace(destination)
            finally:
                temporary_path.unlink(missing_ok=True)
    print(f"Downloaded {destination.relative_to(ROOT)}")


def scaffold(directory, language):
    directory.mkdir(parents=True, exist_ok=True)
    solver = SOLVER_FILES[language]
    for filename, template in ((solver, ROOT / "templates" / solver), ("example.txt", None)):
        contents = template.read_bytes() if template else b""
        try:
            with (directory / filename).open("xb") as file:
                file.write(contents)
        except FileExistsError:
            continue
        print(f"Created {(directory / filename).relative_to(ROOT)}")


def build(source):
    build_dir = ROOT / ".build" / source.parent.relative_to(ROOT)
    build_dir.mkdir(parents=True, exist_ok=True)
    executable = build_dir / "solve"
    compiler = shlex.split(os.environ.get("CXX", "c++"))
    subprocess.run(
        [*compiler, "-std=c++20", "-Wall", "-Wextra", "-pedantic", "-O2",
         str(source), "-o", str(executable)],
        check=True,
    )
    return executable


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    for name, description in (
        ("prep", "Scaffold a day and fetch its input."),
        ("new", "Scaffold a day offline."),
        ("fetch", "Fetch a day's input."),
        ("run", "Run a day's C++ or Python solution."),
    ):
        command = commands.add_parser(name, help=description)
        if name != "fetch":
            command.add_argument(
                "--language", choices=SOLVER_FILES,
                help="Can also be given directly after the command, as in 'prep python'.",
            )
        command.add_argument("year", type=int, nargs="?")
        command.add_argument("day", type=int, nargs="?")
        if name == "run":
            command.add_argument("--example", action="store_true", help="Read local example.txt.")
    commands.add_parser("check", help="Compile C++ and check Python syntax offline.")
    commands.add_parser("schedule", help="Enable daily December downloads on this Mac.")
    commands.add_parser("unschedule", help="Disable daily downloads on this Mac.")
    commands.add_parser("daily", help="Fetch today's input if a puzzle is due.")
    if len(argv) >= 2 and argv[0] in ("prep", "new", "run") and argv[1] in SOLVER_FILES:
        argv[1] = f"--language={argv[1]}"
    args = parser.parse_args(argv)
    now = datetime.now(EST)

    try:
        if args.command == "check":
            for directory in sorted(ROOT.glob("[0-9][0-9][0-9][0-9]/day[0-9][0-9]")):
                for language, filename in SOLVER_FILES.items():
                    source = directory / filename
                    if not source.is_file():
                        continue
                    print(f"Checking {source.relative_to(ROOT)}", flush=True)
                    if language == "cpp":
                        build(source)
                    else:
                        compile(source.read_bytes(), str(source), "exec")
            return
        if args.command == "schedule":
            if sys.platform != "darwin":
                raise ValueError("The daily download scheduler requires macOS.")
            session_cookie(scheduled=True)
            contact_details(scheduled=True)
            launch_agent.install(ROOT, state_directory())
            return
        if args.command == "unschedule":
            launch_agent.remove()
            return
        if args.command == "daily":
            if now.month == 12 and now.day <= days_in_year(now.year):
                destination = ROOT / str(now.year) / f"day{now.day:02}" / "input.txt"
                fetch_input(destination, now.year, now.day, now)
            return

        year, day = puzzle_date(args.year, args.day, now)
        directory = ROOT / str(year) / f"day{day:02}"
        if args.command in ("new", "prep"):
            scaffold(directory, args.language or "cpp")
        if args.command in ("fetch", "prep"):
            fetch_input(directory / "input.txt", year, day, now)
        if args.command == "run":
            language = args.language
            if language is None:
                language = next(
                    (name for name, filename in SOLVER_FILES.items() if (directory / filename).is_file()),
                    "cpp",
                )
            source = directory / SOLVER_FILES[language]
            if not source.is_file():
                raise ValueError(f"Create the solver first with ./aoc.py new {language} {year} {day}.")
            data = directory / ("example.txt" if args.example else "input.txt")
            if args.example and not data.is_file():
                raise ValueError(f"Put your example in {data.relative_to(ROOT)}.")
            if not args.example:
                fetch_input(data, year, day, now)
            invocation = [build(source)] if language == "cpp" else [sys.executable, source]
            with data.open("rb") as input_file:
                # The solution does not need access to the authentication credential.
                env = os.environ.copy()
                env.pop("AOC_SESSION", None)
                subprocess.run(invocation, stdin=input_file, env=env, check=True)
    except (ValueError, OSError, SyntaxError, http.client.HTTPException, subprocess.CalledProcessError) as error:
        parser.exit(1, f"aoc: {error}\n")


if __name__ == "__main__":
    main()
