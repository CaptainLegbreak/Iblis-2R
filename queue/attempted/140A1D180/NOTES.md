
## 2r-6yyw (claude), 2026-12-22 12:38:22Z

# 0x140A1D180 Tracker::Add (slot map insert, then fill the entry)

Best candidate: candidate.cpp (1d180i shape), 378 bytes against 397.

Logic matches: an array of 0x30-byte pointer hash maps at +0xD0 indexed by the byte slot; murmur fmix64 hash; the
lookup walks the chain; a miss allocates a 0x1F8 node (allocator slot 1, align 0x10), links it at the bucket head,
value-initialises the entry, bumps the size and calls the load check 0x140A1E360. The entry then gets the source's
owner (+0x38), kind (+0x22), the slot byte, a 10-byte coordinate block (+0x18) and a cleared flag.

Differences left:
- Zeroing order. The original zeroes [node+0x10,+0x20) with movups, zeroes [+0x1E0,+0x1F8) BEFORE the memset of
  [+0x20,+0x1D8), then sets +0x1D8=8, +0x1E8=0, +0x1E0=0, +0x1F0=1.0f after it. So the nested map looks like
  {count=8; a 24-byte part that is zeroed then constructed}. Tried: whole value-init (one memset 0x1E8), aggregate
  node init (memset 0x1C8), member `{}` initialisers (zeros land after the memset and are removed), a memset ctor
  in the data block (two memsets). None put the 24-byte zero before the memset.
- Registers: the original keeps the key in rbx, the table in rdi, the slot byte in ebp (hence `lea r9,[rbp*2]; add
  r9,rbp`), the node in rsi, and writes the entry fields through a separate `lea rax,[rsi+0x10]`.
