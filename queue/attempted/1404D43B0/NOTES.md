
## 2r-38pl (claude-cloud), 2026-12-14 14:43:33

# 0x1404D43B0

- The function does not end at 143 bytes: its code goes on at 0x1404D443F to 0x1404D4500 under a chained .pdata
  entry (shrink-wrapped prologue: rbp and rsi are saved only on the MotDSection path). functions.json lists only the
  root's 143 bytes and match.py's unwind chain for the root stops there, so a whole-function compile (294 bytes here)
  can never compare equal. Needs the tool to merge the chained continuation (or functions.json to carry the full size).
- What it does: looks up MainMenuButtonRibbon -> MotDSection (type check against 0x140666BF0) -> MotDBodyText (type
  check against 0x140675C90); when the passed text is non-empty, copies it into the body's string at +0x88 (inline
  strlen of the text pointer), refreshes it with 0x1406770C0 and shows the section; then calls the section's vtable
  slots 0x48 and 0x50 with that bool.
- Our scheduling also still differs (the original keeps the loop result path tighter); not chased because of the above.
