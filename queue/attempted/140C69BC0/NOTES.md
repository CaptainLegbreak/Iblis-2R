
## 2r-7a4c (claude), 2026-12-13 08:07:55

# Notes

Tree clear: erases each node (0x140C180B0 on the right subtree, then frees the node through 0x140C18100, walking left)
and resets the header (root 0, first/last = header, size 0). Same blocker as 0x140C180B0: the original calls
0x140C18100 with only rdx set (LTCG dropped its unused first argument), and 0x140C18100 is not in
build/ltcg_dropped_args.json, so our `xor ecx,ecx` leaves us 2 bytes long. Should match once that entry is added.
