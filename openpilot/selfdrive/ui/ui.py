#!/usr/bin/env python3
import os
import sys
import threading
import time
import traceback

import raylib_nb as rl

from openpilot.cereal import messaging
from openpilot.common.hardware import COMMA_HARDWARE
from openpilot.common.realtime import Priority, config_realtime_process
from openpilot.system.ui.lib.application import FontWeight, TextAlignment, gui_app
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets.label import gui_label

try:
  from openpilot.sunnypilot.tylerpilot import toast as _tp_toast
except Exception:
  _tp_toast = None


def _ui_fatal() -> None:
  # TEMP diagnostic: if the UI fails to start, the screen would otherwise just
  # stay on the boot logo (the UI is what draws). Surface the traceback on screen.
  txt = traceback.format_exc()
  print(txt, flush=True)
  try:
    with open("/data/ui_startup_error.txt", "w") as f:
      f.write(txt)
  except OSError:
    pass
  try:
    if not rl.is_window_ready():
      rl.init_window(2160, 1080, "ui error")
    font = rl.get_font_default()
    while not rl.window_should_close():
      rl.begin_drawing()
      rl.clear_background(rl.BLACK)
      y = 20
      for line in txt.splitlines()[:45]:
        rl.draw_text_ex(font, line[:150], rl.Vector2(20, y), 24, 0, rl.RED)
        y += 32
      rl.end_drawing()
    rl.close_window()
  except Exception:
    pass


try:
  from openpilot.selfdrive.ui.layouts.main import MainLayout
  from openpilot.selfdrive.ui.mici.layouts.main import MiciMainLayout
  from openpilot.selfdrive.ui.ui_state import ui_state
except Exception:
  _ui_fatal()
  raise

BIG_UI = gui_app.big_ui()


def _draw_tylerpilot_toast() -> None:
  """Small overlay shown when TylerPilot runs a remote action."""
  if _tp_toast is None:
    return
  try:
    text = _tp_toast.current()
  except Exception:
    text = None
  if not text:
    return
  font_size = 42
  pad = 22
  font = gui_app.font(FontWeight.NORMAL)
  size = measure_text_cached(font, text, font_size)
  w = size.x + pad * 2
  h = font_size + pad
  x = (gui_app.width - w) / 2
  y = 44
  rect = rl.Rectangle(x, y, w, h)
  rl.draw_rectangle_rounded(rect, 0.3, 8, rl.Color(76, 141, 255, 255))
  rl.draw_rectangle_rounded(rl.Rectangle(x + 2, y + 2, w - 4, h - 4), 0.3, 8, rl.Color(20, 22, 28, 235))
  gui_label(rl.Rectangle(x + pad, y, w - pad * 2, h), text, font_size, rl.WHITE, alignment=TextAlignment.CENTER)


def set_core_affinity(cores: set[int]):
  # every thread follows the renderer: they take the GIL it needs, and on its core they only run while it waits for vsync.
  # on another core, that core's realtime processes can preempt one holding the GIL, stalling the renderer for a frame
  os.sched_setaffinity(0, cores)
  for thread in threading.enumerate():
    try:
      if thread.native_id is not None:  # None until it's started
        os.sched_setaffinity(thread.native_id, cores)
    except ProcessLookupError:  # it's already gone
      pass


def main():
  try:
    cores = {5, }
    # the threads it starts don't inherit realtime priority, so they can't hold off the renderer
    config_realtime_process(0, Priority.CTRL_HIGH)
    if COMMA_HARDWARE:
      os.sched_setscheduler(0, os.SCHED_FIFO | os.SCHED_RESET_ON_FORK, os.sched_param(Priority.CTRL_HIGH))
      try:
        set_core_affinity(cores)
      except OSError:  # offline in power save, the render loop moves us once it's back
        pass
    # a thread waiting for the GIL takes it from the one holding it after this long
    sys.setswitchinterval(0.001)

    gui_app.init_window("UI")
    if BIG_UI:
      MainLayout()
    else:
      MiciMainLayout()

    pm = messaging.PubMaster(['uiDebug'])
    for should_render, frame_time, cpu_time in gui_app.render():
      extra_start = time.monotonic()
      ui_state.update()

      if should_render:
        # reaffine after power save offlines our core
        if COMMA_HARDWARE and os.sched_getaffinity(0) != cores:
          try:
            set_core_affinity(cores)
          except OSError:
            pass

        extra_cpu = time.monotonic() - extra_start
        msg = messaging.new_message('uiDebug')
        msg.uiDebug.cpuTimeMillis = (cpu_time + extra_cpu) * 1000
        msg.uiDebug.frameTimeMillis = frame_time * 1000
        pm.send('uiDebug', msg)

        _draw_tylerpilot_toast()
  except Exception:
    _ui_fatal()
    raise


if __name__ == "__main__":
  main()
