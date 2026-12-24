
## 2r-lanes0709-esk (esk), 2026-12-17 07:05:49

Four grounded scratch probes. Guarded owned switch table read proves4->3,5->2,6->9,7->4,8->8,9->10; lexical emitted blocks7,4,6,8,9,5. Flat Flags getter248/native252 but body strongly reordered: default flag block after epilogue, RDXrecord movedR9 toallow dispatcherRDX, repeated typecheck CSE creates CMP EDX,EDX/JNE naturally. No dead branch was intentionally introduced. Wide64 flag return inert248. Meaningful BaseColor helper changes layout but relocation alignment remains off; labelled volatile type view restores separate type snapshots but268. Native repeats null/type/data guards separately threeflags800,400000,100, keepsRDXrecorduntiloverride flag thenactual type75 call. No missing inlined callee. Simple252v248 length does not imply4 actual byte differences; preserve this distinction. Any later solution should use actual accessors/source boundaries, not CFGpadding.

## 2r-8osc (claude), 2026-12-24 01:30:26Z

# 0x14021AEC0 (2r-8osc, 2026-12-23)

two branch targets: after flag 0x800 with no item data the original jumps on to the +0x156 test (0x14021AF77), ours to the next flag test.

int flag getter with the null test inside gives every instruction; only the two je at +0x65 and +0x82 go elsewhere. Tried 6 getter forms, nested and || forms, 250 rewrites.
