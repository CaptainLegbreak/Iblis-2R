
## 2r-cl07 (claude), 2026-12-22 12:18:09Z

# 0x1404EF700

Sends a request (virtual, no direct callers): returns while in state 1, or in state 3/2 when the matching reply (+0x18/+0x20) is already set, or when closed (+0x2F0) or blocked (+0x50); otherwise resets (0x1404EED80), takes the next id (+0x38), sets state 3, records the id as pending (map at +0x40, 0x140517F90) with kind 1 and the current steady-clock time in ns (as TIME_GetNanoseconds in 0x1400394C0), and calls slot 0x20 of the transport at +0x5087E0 in the registry (0x140C062C0) with the id, payload, type and the flag (ninth parameter; four unused parameters before it).

Remaining: the original computes the time before the map insert and keeps it in rbx; our compiler sinks the divisions after the insert call (or goes through a stack temporary when the value is built first), so the frame and registers differ.
