
## 2r-l10m (claude-lane10), 2026-12-22 08:42:43Z

736 of 741 bytes. Everything matches but the end of the escape-decoding loop: after the loop the original writes the terminator through
r9 (the pointer that is copied from rax at the end of each round), ours through rax, and the loop head lacks one nop, which follows from
that length. Writing `*pOut = 0` instead of `*pDest = 0` makes the compiler fold the two pointers into one (732 bytes).
Settled: SHELLEXECUTEINFOW aggregates (second one assigned from a braced list), wcschr result kept in two pointers before its null test,
high and low digit tested in turn, `if (!ShellExecuteExW) { ... } return true;`.
Import slots named by use: 0x1415DCC58 ShellExecuteExW, 0x1415DCC60 FindExecutableW, 0x1415DC478 GetTempPathW.
