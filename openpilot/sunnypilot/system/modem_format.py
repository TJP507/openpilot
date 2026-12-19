"""
Presentation helpers for the modem state JSON written by the AGNOS modem
service to /dev/shm/modem.

Kept free of hardware imports (pyserial/swaglog) so the Cellular settings UI and
its unit tests can format modem state without pulling in hardware dependencies.
"""
from __future__ import annotations

# Human-readable labels for the modem state machine states.
STATE_LABELS = {
  "INITIALIZING": "Initializing",
  "SEARCHING": "Searching",
  "CONNECTING": "Connecting",
  "CONNECTED": "Connected",
  "DISCONNECTING": "Disconnecting",
}


def state_label(state: object) -> str:
  """Short label for a modem state value."""
  if not isinstance(state, str) or not state:
    return "N/A"
  return STATE_LABELS.get(state, state.replace("_", " ").title())
