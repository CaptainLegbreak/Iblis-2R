void sub_0000000140135760();   // 0x0000000140135760

struct Element_14006EFD0
{
    ~Element_14006EFD0();   // 0x0000000140135B60
    char pad[0x1C8];
};

struct Member_14006EFD0
{
    ~Member_14006EFD0();   // 0x0000000140077120
    __declspec(align(16)) char pad[0x10];
};

struct Object_14006EFD0
{
    Object_14006EFD0() { sub_0000000140135760(); }
    bool sub_0000000140135CA0(int nValue);   // 0x0000000140135CA0
    Element_14006EFD0 aElements[8];         // 0x000
    char _unk0xE40[0x10];                   // 0xE40
    Member_14006EFD0 tMember;               // 0xE50
};

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_PlayerIndex;   // 0x0000000141DD2314

// 0x000000014006EFD0
bool sub_000000014006EFD0()
{
    if (g_0000000141DCF25F)
    {
        static Object_14006EFD0 s_tObject;
        if (s_tObject.sub_0000000140135CA0(g_PlayerIndex))
        {
            return false;
        }
    }
    return true;
}
