# PCRE 8.41 generator, carried on from lane 23 (2r-l35k)

Lane 23's generator (docs/handoff/lane23) with the addresses of build 91923, its proven `__restrict`s (`RESTRICT=1`) and a number for sljit's unused `dstw` (`PH=0x100`, for searching only; the source passes 0).
It writes one unit per function from the published source. Paths are of the machine it ran on (`/root/pcre`); the source tree and lane 23's tables (map, syms, items) aren't here.

- `one.py NAME JSON OUT EDIT.py`: one unit; JSON = `{"modes":{callee: p|b|n|f},"na":[noalias],"rs":[__restrict locals]}` (p prototype, b recorded body, n plain static, f inlined)
- `sd.py` diff, `calls.py` calls side by side, `tv.py`/`sw1.py` variants from a file, `ex2.py` every single change by score, `sa.py`, `ms.py` annealing, `mn.py` shrinks a result, `open.py` what is left

Open: match (0x1412520E0), compile_branch (0x14124B070), _pcre_jit_compile (0x141283C10; `e8_jit_compile.py`), compile_xclass_matchingpath (0x1412725D0), sljit_generate_code (0x141263960),
fast_forward_newline (0x14126F830), check_hspace (0x1412717E0). The best sources and notes are in queue/attempted.
