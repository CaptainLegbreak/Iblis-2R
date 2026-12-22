
## 2r-9ydx (claude), 2026-12-22 19:26:21Z

# 0x140B19AA0 (2r-9ydx)
Sister of 0x140B19B40 (see there): `eh:sc`, lock guard, by-value key. r9 is stored to its home slot at entry and never read, so the fourth parameter is something the unwinder needs (a by-value class?); tried: plain pointer, int, 8- and 16-byte structs, classes with a copy constructor or a destructor.
