
## 2r-uct3 (claude), 2026-12-19 23:26:26

# 0x141329340

Sets the session's enabled flag (+0x179) from 0x140BC4EB0(source), calls 0x141320320(&flag, name at +0xB8, length at
+0x120), sets the index at +0xB0 to -1 and stamps +0xAC with the system time in seconds (FILETIME via the
0x141D1CA40 pointer, same conversion as the verified millisecond clocks but / 1e9).

candidate.cpp is 5 bytes off, all slot/register choice:
- the -1 store goes through rdx in the original, rax in ours;
- the original puts the 64-bit stamp in rdx's home (0x38), ours in r8's (0x40), so the second parameter's home stays
  reserved in ours.
Tried: named locals for the session and the flag, the time into a local before the store, a reference parameter, a
zero-initialised stamp, a by-value time point with a separate seconds helper. None moved either.
