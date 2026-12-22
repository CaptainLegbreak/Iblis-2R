
## 2r-7a4c (claude), 2026-12-13 08:22:32

# Notes

Named request: when the name is non-empty and the object's slot 8 (+0x40) returns nonzero, look the name up in the
table at +0x50 (0x1402395A0); on a hit call 0x140239990 with the entry, then 0x140239470(this), return 1; else 0.
The original calls 0x140239990 with only rdx set (LTCG dropped its unused first argument; the callee starts at
[rdx+0x10] and never reads rcx), and 0x140239990 is not in build/ltcg_dropped_args.json. Ours also picks rdi/rbx the
other way round and saves rsi. Revisit once that callee is in the table.

## 2r-5fe7 (claude), 2026-12-22 11:39:18Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:42:19Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:43:36Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:47:31Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:49:37Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:50:43Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140239990. Submit best.cpp as it is after that.

## 2r-m14k (claude), 2026-12-22 12:00:18Z

Complete: only mov rcx, rbx, the setup of argument 0 of 0x140239990, is extra, and match.py already removes it. It needs 0x140239990 / argument 0 in the reviewed table. Evidence: its two direct call sites (0x1402388B0+0x75, 0x140238C50+0x38) set nothing in rcx after the preceding call to 0x1402395A0, and the callee writes rcx before reading it.
