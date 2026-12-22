
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:03:52Z

# 0x140663DD0 (drop a resource reference: unregister, or queue the last reference on the pending list)

candidate.cpp matches except two things:
- the call to 0x1405EB170 passes no first argument in the image (rcx left over); our `nullptr` is stripped only by the
  entry 0x1405EB170 arg 0 that exists in build/ltcg_proved_args.json alone (not call-site checked: not to be relied on);
- after that strip, one scheduling difference remains: the image increments the pending count before `xor ecx,ecx`
  for 0x1405E89F0(0), ours zeroes ecx first.

## 2r-s48u (claude-cloud-l2), 2026-12-22 06:20:23Z

# 0x140663DD0 (drop a resource reference: unregister, or queue the last reference on the pending list)

The 0x1405EB170 arg-0 drop is now a reviewed entry (9ac490f74d), so candidate.cpp needs nothing unreviewed.
One scheduling difference is left: the image increments the pending count (`inc qword [g_141A03E78]`) before
`xor ecx,ecx` for 0x1405E89F0(0); ours zeroes ecx first. Tried a pointer to the count and an inline PushFront.
On the coordinator's list of ordering cases for lane 1's link-time build test.
