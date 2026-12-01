# Advent of Code

My [Advent of Code](https://adventofcode.com/) solutions from 2026 onward. Each puzzle lives in `YEAR/dayDD/` and can use C++20 or Python 3.11+. The C++ template uses the GNU `<bits/stdc++.h>` header. On macOS, set `CXX` to your installed GCC executable, for example `export CXX=g++-15`.

## Start a puzzle

```sh
./aoc.py prep                    # Create solve.cpp and fetch today's input
./aoc.py prep python             # Create solve.py and fetch today's input
./aoc.py prep python 2026 1      # Prepare Python for a specific day
./aoc.py run                     # Run the day’s solver against your input
./aoc.py run python --example    # Run solve.py against local example.txt
./aoc.py new 2026 1              # Scaffold a specific day offline
./aoc.py fetch 2024 25           # Download one released input
./aoc.py check                   # Compile C++ and check Python syntax offline
```

All puzzle commands accept an explicit year and day. Omit them to use the date in EST (UTC−5), the event's release timezone. The runner picks the available solver and defaults to C++ when both files exist. Both solvers share `input.txt` and `example.txt`, which the runner passes on standard input.

## Enable downloads

1. Sign in at [adventofcode.com](https://adventofcode.com/) and copy the value of the `session` cookie from your browser's developer tools under Storage or Application → Cookies.
2. Run these commands from this clone, then paste the cookie at the hidden Keychain prompt. Set `aoc.contact` to an email address or URL where the Advent of Code maintainer can reach you.

   ```sh
   git config --local aoc.contact 'you@example.com'
   /usr/bin/security add-generic-password -U -a advent-of-code -s adventofcode.com -w
   ```

For manual use on another Unix system, supply the cookie as `AOC_SESSION` from your local credential manager. `AOC_CONTACT` can override the local Git setting for manual commands.

`prep`, `fetch`, and `run` reuse the local `input.txt` when it exists. Downloads wait for the puzzle to unlock and allow one request per 15 minutes on this user account, even after failures. The cookie goes directly to Advent of Code over HTTPS and the request identifies this repo and your contact in its User-Agent. Git ignores personal inputs and local examples. GitHub Actions runs the tooling tests and checks both solver languages offline. [Automation guidance](https://www.reddit.com/r/adventofcode/comments/1pa472d/reminder_please_throttle_your_aoc_traffic/) · [Advent of Code FAQ](https://adventofcode.com/about)

## Optional daily downloads on macOS

After saving the cookie in Keychain and setting the local Git contact, run `./aoc.py schedule`. The user LaunchAgent fetches the current day's input at 08:15 Mac local time during December when the puzzle is available. The Mac must be running with your user session active, and macOS can run a job missed during sleep when the Mac wakes. The default log is `~/Library/Application Support/advent-of-code/daily.log`. Disable it with `./aoc.py unschedule`.

## Earlier years

[AoC 2018](https://github.com/filipbodor/AoC-2018) · [AoC 2023](https://github.com/filipbodor/AoC-2023) · [AoC 2024](https://github.com/filipbodor/AoC-2024)
