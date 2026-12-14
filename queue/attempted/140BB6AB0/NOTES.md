
## 2r-8hy5 (claude), 2026-12-14 15:47:21

# 140BB6AB0 cursor position to client, forward, test X-button messages

2 bytes differ: the original saves the third argument in ebx and the fourth in esi; ours the reverse.
Everything else is equal, including the two import calls (GetCursorPos, ScreenToClient fit the
argument shapes) and the int return of the message test (0x20B/0x20C/0xAB/0xAC). Register allocation.
