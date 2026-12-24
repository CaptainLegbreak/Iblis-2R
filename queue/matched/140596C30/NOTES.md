# 0x140596C30 notify callbacks for an id and return its record

- Calls 0x14059B0B0(table, id), then each {function, context} callback in the vector at 0x50..0x58 with
  (context, pArg, id), then returns the 0x6B0-byte record whose index sits in the two-level page table at 0x08
  (page (id >> 8) & 0xFFF, slot id & 0xFF), counted from the records at 0x38.
- The callback end pointer is read once into a local (range-for). The lookup is an inline helper taking the id
  as unsigned long long, which gives the 64-bit `mov rdx, rdi` before the shift.
