# Advent of Code

My [Advent of Code](https://adventofcode.com/) solutions from 2026 onward. Each puzzle lives in `YEAR/dayDD/`. The starter and runner use C++20, with Python 3.11+ and its standard library for tooling. On macOS, the compiler from the Xcode Command Line Tools works.

## Start a puzzle

```sh
./aoc.py prep                  # Scaffold and fetch today's puzzle
./aoc.py run                   # Compile and run against your input
./aoc.py run --example         # Run against your local example.txt
./aoc.py new 2026 1            # Scaffold a specific day offline
./aoc.py fetch 2024 25         # Download one released input
./aoc.py check                 # Compile every C++ solution offline
```

All puzzle commands accept an explicit year and day. Without them, the tool uses the date in EST (UTC−5), the event's release timezone. Day 1 of 2026 is already scaffolded in [`2026/day01/solve.cpp`](2026/day01/solve.cpp). Fill in `example.txt` locally to try a small case. The runner feeds the selected input to the solver on standard input.

## Enable downloads

1. Sign in at [adventofcode.com](https://adventofcode.com/) and copy the value of the `session` cookie from your browser's developer tools under Storage or Application → Cookies.
2. Run these commands from this clone, then paste the cookie at the hidden Keychain prompt. Set `aoc.contact` to an email address or URL where the Advent of Code maintainer can reach you.

   ```sh
   git config --local aoc.contact 'you@example.com'
   /usr/bin/security add-generic-password -U -a advent-of-code -s adventofcode.com -w
   ```

For manual use on another Unix system, supply the cookie as `AOC_SESSION` from your local credential manager. `AOC_CONTACT` can override the local Git setting for manual commands.

`prep`, `fetch`, and `run` reuse the local `input.txt` when it exists. Downloads wait for the puzzle to unlock and allow one request per 15 minutes on this user account, even after failures. The cookie goes directly to Advent of Code over HTTPS and the request identifies this repo and your contact in its User-Agent. Git ignores personal inputs and local examples. GitHub Actions runs the tooling tests and compiles solutions offline. [Automation guidance](https://www.reddit.com/r/adventofcode/comments/1pa472d/reminder_please_throttle_your_aoc_traffic/) · [Advent of Code FAQ](https://adventofcode.com/about)

## Optional daily downloads on macOS

After saving the cookie in Keychain and setting the local Git contact, run `./aoc.py schedule`. The user LaunchAgent fetches the current day's input at 08:15 Mac local time during December when the puzzle is available. The Mac must be running with your user session active, and macOS can run a job missed during sleep when the Mac wakes. The default log is `~/Library/Application Support/advent-of-code/daily.log`. Disable it with `./aoc.py unschedule`.

## Earlier years

[AoC 2018](https://github.com/filipbodor/AoC-2018) · [AoC 2023](https://github.com/filipbodor/AoC-2023) · [AoC 2024](https://github.com/filipbodor/AoC-2024)
