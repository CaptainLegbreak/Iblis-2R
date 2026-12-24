# 0x1409D0070 (lane 4, 2r-l4k9)

Not an r8-r11 case. The call before 0x1409A5990 is the verified Owner::ReleaseResources (0x1409D5260), which is
given the item in rdx. The game then calls 0x1409A5990 without setting rcx: that callee overwrites rcx at +0x11
before reading it, and none of its 4 call sites (0x140A2A3DE, 0x140A2C75D, 0x140A412F1, 0x140A42D7E) sets rcx just
before the call. best.cpp differs only by our `mov rcx, rdi` (62 vs 59 B), so it should be EQUAL once
build/ltcg_dropped_args.json has 0x1409A5990 argument 0 (needs the verifier to check the call sites first).
