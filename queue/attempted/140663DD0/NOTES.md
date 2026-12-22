
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:03:52Z

# 0x140663DD0 (drop a resource reference: unregister, or queue the last reference on the pending list)

candidate.cpp matches except two things:
- the call to 0x1405EB170 passes no first argument in the image (rcx left over); our `nullptr` is stripped only by the
  entry 0x1405EB170 arg 0 that exists in build/ltcg_proved_args.json alone (not call-site checked: not to be relied on);
- after that strip, one scheduling difference remains: the image increments the pending count before `xor ecx,ecx`
  for 0x1405E89F0(0), ours zeroes ecx first.
