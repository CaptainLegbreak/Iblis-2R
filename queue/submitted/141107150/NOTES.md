Stack slots decided the last bytes; each lever is reusable for the bgs client functions around here (0x1410F0000..0x141125000):
- The lock without a guard object (Enter; compare; Leave): a guard kept an extra saved register for the section's address.
- if/else, not an early return: only then does the block's message local share its slot with the callable built in the other branch.
- The callback parameter's class holds its storage as `void* aInline[4]`, the built callable as `unsigned long long aInline[4]`: /GS then
  puts the callable above the captures, as in the image. One class for both puts them the other way round.
- A generated message with three ints, on the stack: clear label and cached size, then position and epoch, then memset the has bits; in
  member order the four ints merge into one xmm store.
