
## 2r-8hy5 (claude), 2026-12-22 08:28:31Z

# 140B41C80 — does "<dir>[/]<hex of a 16-byte key>.index" exist?

Best: 217 vs 219 (scripts: b41c80.py). Everything matches except the inline 7-byte copy of ".index" after the
32 hex characters: the image loads the word first and the dword into r9d (scheduled around the call's argument
setup), ours loads the dword into eax first. Tried memcpy of the literal, strcpy, an extern const char[7] at the
literal's address, a 7-byte struct copy — same code. strcat is worse.
