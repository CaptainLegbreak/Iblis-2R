# 0x140562110 vector of 40-byte entries: swap in new storage

- When the vector has storage, destroys each entry's value (0x140077120 on +8) and frees the block through the
  allocator from 0x14066C7B0 (slot 4); then sets begin, begin + size and begin + capacity from the arguments.
- Types and the destroy loop copied from 0x14052DC50; the entry value is Member_14006EFD0 (the tree names its destructor 0x140077120 that way).
