
## 2r-8hpw (claude), 2026-12-13 00:43:25

# 0x140B36E40
Prepares an entry (0x140B37140), then adds it to its manager's list (+0xA10, 0x140BC8180) under the manager's SRW lock
(+0xAA8). A scoped lock guard (constructor acquires, destructor releases) puts the manager in rdi and the entry in rsi
as the original has them; plain Acquire/Release calls swap those registers.
Left: the original sets the call's second argument first (`mov rdx, rsi; lea rcx, [rdi+0xA10]`), ours the first.
Tried: a struct member for the list, a list member function, an inline Manager::AddEntry, a member function of the
entry, a list pointer local before the guard, a `char*` cast.
