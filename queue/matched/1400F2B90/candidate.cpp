#include <intrin.h>

struct Unit_140076480;
struct Room_140076480;
Room_140076480* sub_0000000140076480(Unit_140076480* pUnit);   // 0x0000000140076480

struct Unit_1400F2B90
{
    int nType;                              // 0x00
    char pad04[0x0C - 0x04];
    int nMode;                              // 0x0C
};

struct Unit_1400F1060;
int sub_00000001400F1060(int nId, Unit_1400F1060* pUnit, int nFirst, int nSecond);   // 0x00000001400F1060

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern char g_0000000141EBE5C5;   // 0x0000000141EBE5C5
extern char g_0000000141EBE5C7;   // 0x0000000141EBE5C7
extern char g_0000000141EC1660;   // 0x0000000141EC1660
extern char g_0000000141EC1661;   // 0x0000000141EC1661
extern char g_0000000141EC1662;   // 0x0000000141EC1662
extern char g_0000000141EC1663;   // 0x0000000141EC1663

struct Context_1400F2B90
{
    char pad00[0x08];
    Unit_1400F2B90* pUnit;                  // 0x08
    char pad10[0x18 - 0x10];
    int nFirst;                             // 0x18
    int nSecond;                            // 0x1C
};

// Once the pending flag is set and none of the four blockers is up, clears it and, for a player in modes 2, 3 or 6
// that is not in a room, sends the matching scrambled id with the context's two values.
// 0x00000001400F2B90
void sub_00000001400F2B90(Context_1400F2B90* pContext)
{
    Unit_1400F2B90* pUnit = pContext->pUnit;
    if (!pUnit || pUnit->nType != 0)
        return;
    g_0000000141EBE5C7 = g_0000000141EBE4B7 ? g_0000000141EBE5C7 : 0;
    if (!g_0000000141EBE5C5)
        return;
    if (g_0000000141EC1660 || g_0000000141EC1661 || g_0000000141EC1662 || g_0000000141EC1663)
        return;
    g_0000000141EBE5C5 = 0;
    if (sub_0000000140076480((Unit_140076480*)pUnit))
        return;
    unsigned int nId;
    switch (pUnit->nMode)
    {
    case 2:
    case 6:
    {
        volatile unsigned int nScrambled = 0xED4DC680;
        nId = (_rotr(nScrambled, 15) ^ 0x67E58250) + 0x151BA736;
        break;
    }
    case 3:
    {
        volatile unsigned int nScrambled = 0x4161CCC0;
        nId = (_rotr(nScrambled + 0x38F0F4C2, 9) + 0x6C55988C) ^ 0x2D92C1EF;
        break;
    }
    default:
        return;
    }
    sub_00000001400F1060(nId, reinterpret_cast<Unit_1400F1060*>(pUnit), pContext->nFirst, pContext->nSecond);
}
