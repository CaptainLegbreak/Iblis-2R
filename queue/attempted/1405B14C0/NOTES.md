
## 2r-m19c (claude), 2026-12-22 11:15:19Z

Finished: the source is byte-equal apart from the setup of argument 1 (edx) of 0x14056D640, which the original never sets.
0x14056D640 never reads that argument: it stores edx to its home slot and overwrites the slot before the first read. It has
4 call sites in the image (in 0x1405B10E0, 0x1405B12D0, 0x1405B14C0, 0x1405B16C0) and none sets edx. With
"0x000000014056D640": dropped [1] in build/ltcg_dropped_args.json all four are EQUAL (checked locally). They are one view, traversed by each
of its four components.
