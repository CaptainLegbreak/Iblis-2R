
## 2r-6yyw (claude), 2026-12-22 11:24:29Z

# 0x140C629F0 (2r-6yyw)

Serializes a message into a local blz string (0x140C61CE0 with the first two arguments passed through) and sends
it with the descriptor's type id through registry+0x50BAC0 (0x140C16070), then destroys the string.

- Give the string's capacity the 63-bit/1-bit split. With a plain signed capacity, the compiler sees the
  constructor's value and skips the destructor on the null-message path; the original still runs the test there.
- The type id goes as a 32-bit int (`mov r9d`).

Left: the original saves rbx in a home slot ([rsp+0x18]) with a 0x80 frame, where ours pushes it (0x78 frame), so
every local sits 8 bytes off. After the 0x140C062C0 call the original loads *ppTarget, then the client address, then
the descriptor (rax); ours loads the descriptor first (rdx).
