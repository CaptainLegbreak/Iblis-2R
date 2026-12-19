# 0x1405D0CC0 vector of 40-byte entries: swap in new storage

- When the vector has storage, destroys each entry's value (0x140085E30 on +8) and frees the block through the
  allocator from 0x1406DC3E0 (slot 4); then sets begin, begin + size and begin + capacity from the arguments.
- Types and the destroy loop copied from 0x14059C580; the entry value is Member_140079D20 (the tree names its destructor 0x140085E30 that way).
