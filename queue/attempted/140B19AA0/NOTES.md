
## 2r-9ydx (claude), 2026-12-22 19:26:21Z

# 0x140B19AA0 (2r-9ydx)
Sister of 0x140B19B40 (see there): `eh:sc`, lock guard, by-value key. r9 is stored to its home slot at entry and never read, so the fourth parameter is something the unwinder needs (a by-value class?); tried: plain pointer, int, 8- and 16-byte structs, classes with a copy constructor or a destructor.

## 2r-c104 (claude), 2026-12-22 21:50:45Z

The guard is built in the fourth parameter's home slot (a union parameter and placement new): that spill and the slot now match. Left: arguments 3 (r9) and 5 (stack) of 0x140B1A620, which the original never sets, and the state of the guard during the call (ip2state: -1 from +0x30, 0 at the release, then terminate).
