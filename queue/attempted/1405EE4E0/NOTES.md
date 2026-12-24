
## 2r-8hpw (claude), 2026-12-21 07:26:40Z

# 0x1405EE4E0: settings record move constructor

candidate.cpp has the right shape (674 of 684 bytes): default member construction (a 0x200-buffer string, two
{int id; String16} names copied from the global default g_0000000141999538/18/20 through 14005CDB0, ints 0 and
4x0xFF, a qword/bool pair, four optional<qword>, a bool), then move assignment of each member (String MoveFrom
0x14007A040 three times, the 4 ints as one 16-byte copy, the optionals, the bool).

Remaining:
- the original saves rbx, rbp, rsi, rdi (rbx unused); ours saves two.
- zero members are stored from `xor eax,eax` (qword 0x290 and every bool), ours as immediates.
- each optional move goes through a 16-byte temporary at rsp+0x20: on the empty-source path the original reads
  the temporary's (uninitialised) value and tests the flag again before resetting. Ours threads straight to the
  reset. Tried: by-value operator= (copy-and-swap), an explicit temporary bound to operator=(&&), a non-trivial
  value type. None kept the temporary in memory.
