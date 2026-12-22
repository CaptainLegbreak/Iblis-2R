
## 2r-5d28 (claude), 2026-12-12 22:50:06

LTCG register knowledge: the original calls sub_A185A0 without setting rcx after sub_A47F50, so link-time codegen knew rcx (the object) survives sub_A47F50; per-unit compile has to keep the object in a callee-saved register (72 B vs 59).

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 00:37:15Z

# 0x140A42D60 (lane 4, 2r-l4k9)

Not an r8-r11 case. The call before 0x140A185A0 is the verified Owner::ReleaseResources (0x140A47F50), which is
given the item in rdx. The game then calls 0x140A185A0 without setting rcx: that callee overwrites rcx at +0x11
before reading it, and none of its 4 call sites (0x140A2A3DE, 0x140A2C75D, 0x140A412F1, 0x140A42D7E) sets rcx just
before the call. best.cpp differs only by our `mov rcx, rdi` (62 vs 59 B), so it should be EQUAL once
build/ltcg_dropped_args.json has 0x140A185A0 argument 0 (needs the verifier to check the call sites first).
