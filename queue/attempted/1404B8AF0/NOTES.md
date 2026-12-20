
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:51:00

Four-attempt wrapper over sub_1404B8A40 (level/mode pairs 0/0, 100/0, 100/15, 100/1), returning true on the first success.
Logic exact. The only difference is the callee's unnamed 5th parameter (int, stack slot [rsp+0x20]): the original never stores it, so it needs a build/ltcg_dropped_args.json entry for 0x1404B8A40 arg 4. With that entry this source should match.
