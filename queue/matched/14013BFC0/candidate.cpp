void sub_0000000140135760();   // 0x0000000140135760

struct Element_14013BFC0
{
    ~Element_14013BFC0();   // 0x0000000140135B60
    char pad[0x1C8];
};

struct Member_14013BFC0
{
    ~Member_14013BFC0();   // 0x0000000140077120
    __declspec(align(16)) char pad[0x10];
};

struct Object_14013BFC0
{
    Object_14013BFC0() { sub_0000000140135760(); }
    Element_14013BFC0 aElements[8];         // 0x000
    char _unk0xE40[0x10];                   // 0xE40
    Member_14013BFC0 tMember;               // 0xE50
};

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Set_1400BD770;
bool sub_00000001400BD770(const Set_1400BD770* pSets, unsigned int nIndex, int nKey);   // 0x00000001400BD770
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);
struct SettingsView_14013BFC0
{
    char pad00[0x5C];
    unsigned char n5C;                               // 0x5C
};
struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
inline Object_14013BFC0& GetInput_14013BFC0()
{
    static Object_14013BFC0 s_tObject;
    return s_tObject;
}
// Whether the setting at 0x5C is 1.
inline bool IsMode1_14013BFC0()
{
    if (g_0000000141D22448)
        return reinterpret_cast<SettingsView_14013BFC0*>(g_0000000141D22448)->n5C == 1;
    return false;
}
// Whether the key bound to 0x400 is down: from the input tables when they are in use, else from the shift key itself.
// 0x000000014013BFC0
bool sub_000000014013BFC0()
{
    bool bResult = false;
    if (!IsMode1_14013BFC0())
    {
        if (g_0000000141DCF25F)
            bResult = sub_00000001400BD770(reinterpret_cast<const Set_1400BD770*>(&GetInput_14013BFC0()), g_PlayerIndex, 0x400);
        else
            bResult = ((unsigned int)GetKeyState(16) >> 15) & 1;
    }
    return bResult;
}
