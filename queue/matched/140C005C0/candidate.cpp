extern "C" int __cdecl isspace(int c);

// 0x0000000140C005C0
bool sub_0000000140C005C0(char c)
{
    return c != 0 && !isspace(c);
}
