# round_twins_wide3 scan rules

Source: `work/scan/round_twins_wide3_scan.py`, output `work/scan/round_twins_wide3.json`.

## Candidate pool

Unmatched functions from `build/functions.json` (origin/main), states
`unattributed`, `named_unfiled` and `middleware`; size 16-2000 bytes; at least
5 decoded instructions. Skipped: every VA in `queue/matched`, `queue/attempted`,
`queue/submitted`, `queue/claimed`, `queue/untried`; `tools/skip_list.txt`;
`work/scan/never_attempted_notes.md`; every VA in the known dead sets:

- object factories, `1409xxxx` FreeType, `14086xxx`;
- five protobuf repeated-string load-order cases;
- close-miss set, 11 two-string arena cases;
- `0x1415AAAD0`, `0x140BC72B0`, thunks `1413727B0 1415DBC40 1415DBD40`;
- group `0x1415303E0` and its old exclusions (`1413F3A10`, `141405640`;
  old arena family `141547104 141547158 1415471DC 141547260 14154729C
  14156FA78 14156FAB4`).

## Pair rules (widened from round_twins_wide2)

1. **Shape rule** - normalized opcode token shape (register *classes* GPR/R8/
   STK/XMM/YMM/RIP, immediates masked to `I`, memory operands by base/index
   class). Pairs may have any byte-size difference up to
   `max(128, 50% of the larger function)` - gaps of 16+ bytes are allowed -
   requiring at least one byte-size difference, token edit distance <= 5,
   ratio >= 0.80, and token-length difference <= 12.
2. **Callee + constant-pool rule** - pairs with the same non-empty direct
   callee set (direct calls plus IAT call slots) and the same constant pool
   (immediate constants and RIP-relative data references), byte-size gap
   >= 16, and token ratio >= 0.40 are paired even when lengths differ more.

Pairs are unioned into connected components; every component with >= 2
members is a group. Groups are sorted smallest first.

## Tagging

A group is `middleware` when all members are middleware, else `target`.
Middleware signals (same rules as `work/scan/middleware_shapes.md`):

- `functions.json` state `middleware` (includes library modules FMOD, MSVC
  runtime, protobuf, Botan, ICU, libvpx, bgs-sdk, Granny, NVIDIA NGX);
- FMOD null-object getter stub (`test rcx,rcx; lea rax,[rcx+...]; cmove`);
- FMOD float logger wrapper (`cmove` + `movss`/`cvtps2pd`);
- platform import wrapper (tiny function calling an import slot);
- UCRT/vcruntime guard-dispatch thunk (`lea r8/r9/rdx,[rip...]` + small `ecx`
  + call);
- guarded static init with a TLS guard (`gs:` / TLS reference);
- dense library run with no game data (both direct neighbours state
  middleware).

Fields per group: `class` (`target`|`middleware`), `class_reason`,
`middleware_members`, `library_modules`, `members` (va, size, tokens, name,
module), `lead_pair` (a, b, size_a, size_b, token_diff, ratio, size_gap,
kind), `pair_kinds`. Document totals: `candidate_count`, `tokenized_count`,
`pair_count`, `group_count`, `target_group_count`, `middleware_group_count`.

## Result of this pass

- 11,272 eligible unmatched candidates, 11,268 tokenized.
- 706 pairs -> 187 groups: 27 target, 160 middleware.
