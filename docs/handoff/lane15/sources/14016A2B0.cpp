void sub_00000001401619A0();   // 0x00000001401619A0

struct Element_14016A2B0
{
    ~Element_14016A2B0();   // 0x0000000140161DA0
    char pad[0x1C8];
};

struct Member_14016A2B0
{
    ~Member_14016A2B0();   // 0x0000000140085E30
    __declspec(align(16)) char pad[0x10];
};

struct Object_14016A2B0
{
    Object_14016A2B0() { sub_00000001401619A0(); }
    Element_14016A2B0 aElements[8];         // 0x000
    char _unk0xE40[0x10];                   // 0xE40
    Member_14016A2B0 tMember;               // 0xE50
};

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Set_1400D4F00;
bool sub_00000001400D4F00(const Set_1400D4F00* pSets, unsigned int nIndex, int nKey);   // 0x00000001400D4F00
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);
struct SettingsView_14016A2B0
{
    char pad00[0x5C];
    unsigned char n5C;                               // 0x5C
};
struct Settings_077F30;
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
inline Object_14016A2B0& GetInput_14016A2B0()
{
    static Object_14016A2B0 s_tObject;
    return s_tObject;
}
// Whether the setting at 0x5C is 1.
inline bool IsMode1_14016A2B0()
{
    if (g_0000000141E11688)
        return reinterpret_cast<SettingsView_14016A2B0*>(g_0000000141E11688)->n5C == 1;
    return false;
}
// Whether the key bound to 0x400 is down: from the input tables when they are in use, else from the shift key itself.
// 0x000000014016A2B0
bool sub_000000014016A2B0()
{
    bool bResult = false;
    if (!IsMode1_14016A2B0())
    {
        if (g_0000000141EBE4B7)
            bResult = sub_00000001400D4F00(reinterpret_cast<const Set_1400D4F00*>(&GetInput_14016A2B0()), g_PlayerIndex, 0x400);
        else
            bResult = ((unsigned int)GetKeyState(16) >> 15) & 1;
    }
    return bResult;
}
