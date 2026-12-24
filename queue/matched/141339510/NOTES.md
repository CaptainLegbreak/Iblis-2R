# 0x141339510 Message_141339510::Clear (protobuf lite Clear)

- Two string fields (bits 0 and 4) cleared when not the shared empty default g_0000000141CFBD30.
- Sub-message at +0x58 (bit 5) cleared inline: 32-byte value block, its has bits, its unknown string.
- The scalars at +0x40 and +0x50 are zeroed with memset(&field, 0, sizeof field). Plain `= 0`
  stores let the compiler keep the has bits in a register; the original reloads them from memory
  after the memsets and uses a separate zero register.
