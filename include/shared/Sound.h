#pragma once
#include <thread>
#include <windows.h>

// Play a short confirmation tone without blocking the caller.
//
// Beep() is synchronous: it returns only after the tone finishes. Both the Qt
// dashboard and the HUD window run on the main thread, so a plain Beep(1000, 80)
// froze the whole UI (and the HUD's repaint) for 80 ms on every click or
// hotkey. Playing it on a throwaway thread keeps the UI responsive.
inline void PlayCue(DWORD freq, DWORD ms) {
  std::thread([freq, ms]() { Beep(freq, ms); }).detach();
}
