extern "C" int __cdecl isspace(int c);

// 0x0000000141335AC0
bool sub_0000000141335AC0(char c)
{
    return c != 0 && !isspace(c);
}
