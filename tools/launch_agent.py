"""Opt-in macOS schedule for fetching puzzle inputs."""

import os
from pathlib import Path
import plistlib
import subprocess
import sys

LABEL = "com.filipbodor.advent-of-code"


def location():
    if sys.platform != "darwin":
        raise ValueError("The daily download scheduler requires macOS.")
    return Path.home() / "Library" / "LaunchAgents" / f"{LABEL}.plist"


def launchctl(*arguments, **kwargs):
    return subprocess.run(["/bin/launchctl", *arguments], **kwargs)


def install(root, state):
    path = location()
    domain = f"gui/{os.getuid()}"
    if path.exists():
        raise ValueError("A daily download is already configured. Run unschedule before reinstalling.")
    path.parent.mkdir(parents=True, exist_ok=True)
    state.mkdir(parents=True, mode=0o700, exist_ok=True)
    log = str(state / "daily.log")
    with path.open("xb") as file:
        plistlib.dump({
            "Label": LABEL,
            "ProgramArguments": [sys.executable, str(root / "aoc.py"), "daily"],
            "WorkingDirectory": str(root),
            "EnvironmentVariables": {"PATH": "/usr/bin:/bin", "XDG_STATE_HOME": str(state.parent)},
            "StartCalendarInterval": {"Month": 12, "Hour": 8, "Minute": 15},
            "StandardOutPath": log,
            "StandardErrorPath": log,
        }, file)
    try:
        launchctl("bootstrap", domain, str(path), check=True)
    except subprocess.CalledProcessError:
        path.unlink()
        raise
    print(f"Daily downloads are scheduled for 08:15 local time in December. Log: {log}")


def remove():
    path = location()
    service = f"gui/{os.getuid()}/{LABEL}"
    if launchctl("print", service, capture_output=True).returncode == 0:
        launchctl("bootout", service, check=True)
    path.unlink(missing_ok=True)
    print("Daily downloads are disabled.")
