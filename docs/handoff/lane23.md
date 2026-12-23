# Lane 23 (chat 2r-l23w), Dec 23 2026

## 1. State
- Lane 14's 38 static tables: all submitted.
- PCRE (0x1412CC3E0 to 0x14130AB70): the game has **PCRE 8.41** with sljit, 8 bit, UTF, UCP and JIT on, link size 2, newline 10. Its published source is used as is, cut down to
  what each function needs (`docs/handoff/lane23/pcre/gen.py` does that). Licence text: `NOTICE-PCRE.txt`.
- Submitted: 53 without anything odd. Nine more (0x1412CC3E0, 0x1412D55D0, 0x1412E5FC0, 0x1412E61E0, 0x1412ED100, 0x1412FD9D0, 0x141301D90, 0x141302090, 0x141304850) use `__restrict`
  on one parameter and were asked back in verifier-requests.md; sources and proofs in `lane23/restrict`. Plain source comes close only.
- Equal, waiting for the checker changes in `lane23/checker` and/or the entry 0x1412EDC90 argument 4: 0x1412F9680, 0x141303B80, 0x1412FE210, 0x1412FFB30, 0x1413010C0, 0x141308060.
- 0x1412C4000 to 0x1412CC3E0 is the web socket client of Blizzard's bgs-sdk with a SHA-256, not PCRE. Left alone.

## 2. PCRE functions still open, and the exact difference
| function | difference |
|---|---|
| 0x1412E6BF0 pcre_study (705) | original keeps `study` in its own register and its flags in eax; ours folds it into extra+40h. pcre_fullinfo is inlined and folded (done in gen's spec) |
| 0x1412E8440 sljit_generate_code (649) | the jump type sits in r9, ours in r8; also 0x1412E82D0 argument 4 isn't set (one call site, 0x1412E854C) |
| 0x1412F39F0 fast_forward_first_n_chars (2259) | six bytes: the two loads of three commutative operations in the other order. Declaration order, helpers, flags and rewording don't change it |
| 0x1412FAAB0 compile_char1_matchingpath (6079) | same kind: `or r12, rbx` for `or rbx, r12`, twice, and one pair of loads. Needs the bodies of check_str_end, char_has_othercase, char_get_othercase_bit |
| 0x1412F6410 check_hspace (746) | one call's `mov [rsp+20h], 1` three places later. The dropped argument's instruction shifts the scheduler's window; the stand-in doesn't cure that |
| 0x1412F42D0 fast_forward_newline (2055) | same, plus a loop's padding. Needs check_newlinechar inlined |
| 0x1412F7200 compile_xclass_matchingpath (9336) | same, at +0x1993 and +0x1B62 |
| 0x1413088C0 _pcre_jit_compile (8868) | the link knew that private_data_size and the new compiler block aren't reachable otherwise and keeps them in registers |
| 0x1412D6C30 match (55796) | register choice from the start (r12 holds zero, table base loaded again each time) |
| 0x1412CFBC0 compile_branch, 0x1412D58A0 pcre_compile2, 0x1412E4630 pcre_exec | constants and no-alias facts from the callers (errorptr never null, tables null) |

## 3. How to go on
Copy `lane23/pcre` to /root/pcre, unpack pcre-8.41.tar.gz (SourceForge) there as s8.41, run align.py and syms.py for map.pkl and syms.pkl.
`climb.py name` searches how each callee must be given (p prototype, b body kept out of line, n plain static body, f forced inline), `cd.py name 2` shows the difference,
`mt.py name '{"callee":"b"}'` runs match.py and keeps an equal source in ok/, `ps.sh VA...` claims and submits.
