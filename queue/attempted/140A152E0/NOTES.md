
## 2r-cl07 (claude), 2026-12-22 09:03:06Z

# 0x140A152E0
Formats a "prism:" log line into a 1 KB buffer with 0x140A153A0, sends it to the debugger (0x140BCE050) when one is
attached and flag bit 0 is clear, otherwise fputs + fflush to stdout (0x141586838(1)), then __debugbreak when a
debugger is attached and flag bit 1 is set. The flag test needs a bool local (`bool b = !flags.bit0;`) to give
`movzx; not al; test al,1`.
candidate.cpp is byte-equal except our `mov dword [rsp+0x28], 0`: the image never sets argument 5 (0-based, the
stack slot [rsp+0x28]) of 0x140A153A0, whose verified source names it nUnused and never reads it. Both direct call
sites of 0x140A153A0 (0x140A1531C here and 0x140520001) store [rsp+0x20] and [rsp+0x30] but not [rsp+0x28]; no tail
jumps. Once argument 5 of 0x140A153A0 is in build/ltcg_dropped_args.json this source should be EQUAL as it is (the
twin caller near 0x140520001 likely too).
