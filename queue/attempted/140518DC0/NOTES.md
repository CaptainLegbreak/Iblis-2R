
## 2r-cx7a (claude), 2026-12-22 09:02:14Z

Source complete; only dropped arguments are left. 0x140519060 (the node's piecewise constructor) is called with rcx = node, r9 = key tuple, [rsp+20h] = value tuple; nothing sets edx or r8d (the original has neither xor), ours sets both to 0 and everything after moves with it. This is the callee's only call site, and the callee overwrites rdx before reading it and never reads r8. It needs an entry in build/ltcg_dropped_args.json for 0x140519060 args 1 and 2 (reviewed there), then this source should match as it stands.
