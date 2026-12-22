
## 2r-c104 (claude), 2026-12-22 03:49:43Z

Registry::RemoveMember(u32 id): finds id in a hash table (+0xF58, murmur3 fmix64), copies the entry's shared pointer,
finds the member's group (key +0x48) in a second table (+0xF38, u64 keys), copies its shared pointer, and removes the
id from the group's int array (+0xD0 data, +0xD8 size) by moving the last id into its place; then resets the entry's
shared pointer.

Settled (best source): all control flow, both table lookups, the shared pointer copy (count loop
`while (n) { if (compare_exchange_weak(n, n + 1)) return true; } return false;`, and on failure only the object pointer
becomes null, not the control block), releases and register use everywhere else.

Left, +0x156..+0x1C5 only: the original decrements the size as `mov r8,[rdx+0xD8]; lea rax,[r8-1]; mov [rdx+0xD8],rax`
where ours becomes `dec qword ptr [r8+0xD8]`, and with it the group pointer is in rdx and the first size in r8 (ours r8
and rax). So the old size had one more use when registers were chosen, which later vanished. Tried: local copies,
post-decrement, std::exchange, Resize by value and by reference, PopBack with trivial destruction, erase(first, last)
with memcpy/memmove/std::move, a bitfield size, std::find, C++17.
