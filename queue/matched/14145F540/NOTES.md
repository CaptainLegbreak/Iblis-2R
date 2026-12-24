# 0x14145F540

Copy constructor of Tree_140510DA0 (header node doubles as end: root, first, last, a byte at 0x18, size): starts empty, and if the source differs, clears (0x140510DA0), clones the root (0x140562AF0 with this as parent) and walks to the leftmost and rightmost nodes, then copies the size. Uses the tree type of 0x140510DA0 so the prototype matches.
