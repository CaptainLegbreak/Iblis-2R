void sub_00000001401619A0();   // 0x00000001401619A0

struct Element_140079D20
{
    ~Element_140079D20();   // 0x0000000140161DA0
    char pad[0x1C8];
};

struct Member_140079D20
{
    ~Member_140079D20();   // 0x0000000140085E30
    __declspec(align(16)) char pad[0x10];
};

struct Object_140079D20
{
    Object_140079D20() { sub_00000001401619A0(); }
    bool sub_0000000140161EE0(int nValue);   // 0x0000000140161EE0
    Element_140079D20 aElements[8];         // 0x000
    char _unk0xE40[0x10];                   // 0xE40
    Member_140079D20 tMember;               // 0xE50
};

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

// 0x0000000140079D20
bool sub_0000000140079D20()
{
    if (g_0000000141EBE4B7)
    {
        static Object_140079D20 s_tObject;
        if (s_tObject.sub_0000000140161EE0(g_PlayerIndex))
        {
            return false;
        }
    }
    return true;
}
