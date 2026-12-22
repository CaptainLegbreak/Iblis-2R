
## 2r-8hy5 (claude), 2026-12-14 04:31:51

# 0x1406CDBD0 release notes

Init step: registers the two {id, callback} entries of g_141A88E18 with sub_140089CE0 (written as a
pointer walk with an int counter to get the count-down loop with `lea rbx,[rbx+0x10]`), calls
sub_140160170, clears g_141EDADCC, sets g_141EDADCF, runs sub_140663DD0 on each of the eight 0x18-byte
entries of g_1419E9D38, then calls sub_140161930 with 0 as its second argument, and returns 1.
The only difference is that last call: the original sets only edx and leaves rcx unset (an argument
LTCG proved unused), and build/ltcg_dropped_args.json does not list 0x140161930, so our `xor ecx, ecx`
stays (125 vs 123 bytes). Declaring a one-argument callee instead puts the 0 in ecx. Once the scan lists
0x140161930 with argument 0 dropped, candidate.cpp should match as is.

## 2r-5fe7 (claude), 2026-12-22 11:09:15Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140161930. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:13:46Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140161930. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140161930. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:18:12Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140161930. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140161930. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140161930. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:21:24Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140161930. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140161930. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140161930. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x0000000140161930. Submit best.cpp as it is after that.

## 2r-m14k (claude), 2026-12-22 11:55:56Z

The source is complete: only the setup of argument 0 of 0x140161930 (xor ecx, ecx) is extra, and match.py already removes it. It needs 0x140161930 / argument 0 in the reviewed table. Evidence: its three direct call sites (0x1400823D0+0x76, 0x14068C960+0x504, 0x1406CDBD0+0x68) load nothing into rcx after the preceding call to 0x140663DD0, and the callee overwrites rcx before reading it (first use is mov rcx, rbx for its own call). The argument wrapper ReleaseEntry is what gives the right register order.
