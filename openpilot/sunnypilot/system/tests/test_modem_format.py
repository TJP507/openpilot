"""Unit tests for the modem state presentation helpers used by the UI."""
from __future__ import annotations

from openpilot.sunnypilot.system import modem_format as f


def test_state_label():
  assert f.state_label("CONNECTED") == "Connected"
  assert f.state_label("CONNECTING") == "Connecting"
  assert f.state_label("DISCONNECTING") == "Disconnecting"
  assert f.state_label("SOME_NEW_STATE") == "Some New State"
  assert f.state_label("") == "N/A"
  assert f.state_label(None) == "N/A"
