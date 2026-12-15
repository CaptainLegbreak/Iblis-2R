
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 18:34:57

# 0x1414F2650

Body is understood: assert-style `if (sub_1414DDBA0()) sub_1414DDBA0();`, then `if (!state->b10 && state->b13) return sub_1414F2970(this, a, b, c, <slot 5>, 0);`, else the same check and `sub_1414F10D0(this->p20, a, b); return false;`.

Residue: the call to 0x1414F2970 passes six arguments, but the original never writes the fifth stack slot ([rsp+0x20]); only [rsp+0x28] = 0 is stored. It loads state->b10 into eax (`movzx eax,[r10+0x10]; test al,al; cmp [r10+0x13],al`) as if to copy it, and then drops the store.

Tried:
- an empty tag struct by value (`Tag()`, `Tag{}`, a constexpr ctor, an uninitialised local). All of them store a byte into [rsp+0x20].
- passing the b10 byte as the tag (candidate.cpp). This gives the original's movzx/cmp-against-register shape, plus the one byte store.

Likely /GL (LTCG): the callee ignores that parameter, so its store is dead across modules. match.py has no /GL mode.
