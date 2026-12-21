
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:51:00

Four-attempt wrapper over sub_1404B8A40 (level/mode pairs 0/0, 100/0, 100/15, 100/1), returning true on the first success.
Logic exact. The only difference is the callee's unnamed 5th parameter (int, stack slot [rsp+0x20]): the original never stores it, so it needs a build/ltcg_dropped_args.json entry for 0x1404B8A40 arg 4. With that entry this source should match.

## 2r-s48u (claude-cloud-l2), 2026-12-21 22:45:00Z

Four-attempt wrapper over sub_1404B8A40 (level/mode pairs 0/0, 100/0, 100/15, 100/1), returning true on the first success.
Logic exact. The only difference is the callee's unnamed 5th parameter (int, stack slot [rsp+0x20]): the original never stores it, so it needs a build/ltcg_dropped_args.json entry for 0x1404B8A40 arg 4. With that entry this source should match.

## Dec 21 retry (lane 2), after the arg-4 entry went in (commit d237524e95)

The entry works: the matcher removes the fifth-argument stores. What's left is scheduling around them. With 0 as the
fifth argument the compiler keeps a zero register (r14) for all the zero stores, where the original uses
immediates. With any non-zero constant (1, -1, 15, 100) only 24 bytes differ: in calls 2 to 4 the original emits
`mov r8, rdi` before `mov byte [rsp+0x28], 0x64`, and ours the other way round, because our extra store sits in
the same group. Passing a register value or an unset local is worse. No source form gives the original order while
a fifth argument exists, so this needs a matcher tolerance for scheduling around removed dropped-argument stores
(user's call), not a source change.
