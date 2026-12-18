// Logs "Working in: %s" with the folder 0x140A00040 returns (tail call into the logger 0x1400A7360).

struct sub_0000000140A00040_Block;

sub_0000000140A00040_Block* sub_0000000140A00040();   // 0x0000000140A00040
void sub_00000001400A7360(const char* szMessage, ...);   // 0x00000001400A7360
// iblis: differs the logger takes a printf format and its arguments here; the verified callers declare it with the message only

// 0x00000001400A38F0
void sub_00000001400A38F0()
{
    sub_00000001400A7360("Working in: %s", sub_0000000140A00040());
}
