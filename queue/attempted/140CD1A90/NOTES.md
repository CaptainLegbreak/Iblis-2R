
## 2r-7a4c (claude), 2026-12-22 10:56:20Z

# 0x140CD1A90 notes

Message handler: for an input message whose action is "BindingDown" or "BindingUp" with payload key 0x23,
call 0x140CD1B70(down?); then hand the message to 0x14066D900 when its target hash is 0x4AE067C6248B6042,
else to 0x140673A30 (both tail calls). candidate.cpp has the logic; 204 vs 218 bytes.
Still different: what is kept in registers. The original loads the target once after the first hash call and
keeps it in rbp for the final compare (reloading it only after the 0x140CD1B70 call), and reads the action
fresh for each compare; ours re-reads the target and keeps the action in rsi across the second hash call.
