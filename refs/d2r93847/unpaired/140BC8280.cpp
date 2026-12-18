// True when 0x140C52520, 0x140C5CD90 and 0x140C5EB00 all succeed. Written from the disassembly.

bool sub_0000000140C52520();   // 0x0000000140C52520
bool sub_0000000140C5CD90();   // 0x0000000140C5CD90
bool sub_0000000140C5EB00();   // 0x0000000140C5EB00

// 0x0000000140BC8280
bool sub_0000000140BC8280()
{
    if (sub_0000000140C52520() && sub_0000000140C5CD90() && sub_0000000140C5EB00())
    {
        return true;
    }

    return false;
}
