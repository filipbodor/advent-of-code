from datetime import datetime
from pathlib import Path
import plistlib
import tempfile
import unittest
from unittest.mock import patch

import aoc
from tools import launch_agent


class PuzzleDateTests(unittest.TestCase):
    def test_calendar_changes_after_2024(self):
        now = datetime(2026, 12, 12, tzinfo=aoc.EST)
        self.assertEqual(aoc.puzzle_date(None, None, now), (2026, 12))
        self.assertEqual(aoc.puzzle_date(2024, 25, now), (2024, 25))
        with self.assertRaises(ValueError):
            aoc.puzzle_date(2025, 13, now)

    def test_default_date_outside_event(self):
        with self.assertRaises(ValueError):
            aoc.puzzle_date(None, None, datetime(2026, 12, 13, tzinfo=aoc.EST))


class DownloadTests(unittest.TestCase):
    def setUp(self):
        self.temp = self.enterContext(tempfile.TemporaryDirectory())
        self.root = Path(self.temp)
        self.destination = self.root / "2026" / "day01" / "input.txt"
        self.now = datetime(2026, 12, 1, tzinfo=aoc.EST)
        self.enterContext(patch.object(aoc, "ROOT", self.root))
        self.enterContext(patch.object(aoc, "state_directory", return_value=self.root / "state"))
        self.session = self.enterContext(patch.object(aoc, "session_cookie", return_value="test"))
        self.enterContext(patch.object(aoc, "contact_details", return_value="test@example.com"))
        self.request = self.enterContext(patch.object(aoc, "request_input", return_value=b"fixture\n"))

    def test_leaves_puzzle_locked_until_midnight_est(self):
        before_release = datetime(2026, 11, 30, 23, 59, tzinfo=aoc.EST)
        with self.assertRaisesRegex(ValueError, "unlocks"):
            aoc.fetch_input(self.destination, 2026, 1, before_release)
        self.session.assert_not_called()
        self.request.assert_not_called()

    def test_reuses_local_input_without_credentials(self):
        aoc.fetch_input(self.destination, 2026, 1, self.now)
        aoc.fetch_input(self.destination, 2026, 1, self.now)
        self.assertEqual(self.destination.read_bytes(), b"fixture\n")
        self.request.assert_called_once_with(2026, 1, "test", "test@example.com")
        self.session.assert_called_once()

    def test_failed_attempt_is_throttled_and_does_not_create_input(self):
        self.request.side_effect = ValueError("Rejected")
        with self.assertRaisesRegex(ValueError, "Rejected"):
            aoc.fetch_input(self.destination, 2026, 1, self.now)
        with self.assertRaisesRegex(ValueError, "Wait"):
            aoc.fetch_input(self.destination, 2026, 1, self.now)
        self.assertFalse(self.destination.exists())
        self.request.assert_called_once()


class RequestTests(unittest.TestCase):
    def test_http_redirect_is_rejected_without_following_it(self):
        with patch.object(aoc.http.client, "HTTPSConnection") as factory:
            connection = factory.return_value
            connection.getresponse.return_value.status = 302
            with self.assertRaisesRegex(ValueError, "Check your session"):
                aoc.request_input(2026, 1, "test", "test@example.com")
            factory.assert_called_once_with("adventofcode.com", timeout=30)
            connection.request.assert_called_once()
            connection.close.assert_called_once()


class ScheduleTests(unittest.TestCase):
    def test_schedule_stores_only_paths_and_calendar(self):
        root = Path(self.enterContext(tempfile.TemporaryDirectory()))
        path = root / "LaunchAgents" / "agent.plist"
        with patch.object(launch_agent, "location", return_value=path):
            with patch.object(launch_agent, "launchctl") as launchctl:
                launch_agent.install(root, root / "state")
                with path.open("rb") as file:
                    agent = plistlib.load(file)
                self.assertEqual(agent["ProgramArguments"][1:], [str(root / "aoc.py"), "daily"])
                self.assertEqual(agent["StartCalendarInterval"], {"Month": 12, "Hour": 8, "Minute": 15})
                self.assertEqual(set(agent["EnvironmentVariables"]), {"PATH", "XDG_STATE_HOME"})
                launchctl.assert_called_once()
                launchctl.return_value.returncode = 0
                launch_agent.remove()
        self.assertFalse(path.exists())
