// The dialogs of the panels: opens one in the middle of the part of the screen that the interface may use.
struct UI
{
    char pad00[0xB9];
    bool bHD;                               // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
float sub_00000001405E6500();   // 0x00000001405E6500

struct Size_1405E65F0
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04

    Size_1405E65F0 operator/(int n) const { return { nWidth / n, nHeight / n }; }
};
struct Rect_1405E65F0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    Size_1405E65F0 tSize;                   // 0x08

    Rect_1405E65F0() : nX(0), nY(0), tSize{0, 0} {}
    explicit Rect_1405E65F0(float fScale);   // 0x00000001405E65F0
};
__forceinline Rect_1405E65F0 GetScaledRect() { return Rect_1405E65F0(sub_00000001405E6500()); }
// The part of the screen that the interface may use; nothing while there is no interface.
__forceinline Rect_1405E65F0 GetSafeRect()
{
    return g_0000000141E076A8 ? GetScaledRect() : Rect_1405E65F0();
}

static __forceinline Size_1405E65F0 SizeOf(const Rect_1405E65F0& t) { return t.tSize; }
struct Request_140164DD0;
Request_140164DD0* sub_0000000140164DD0(int nX, int nY, void* pfnCancel, void* pArg4, int nFlag);   // 0x0000000140164DD0
// iblis: differs it returns the dialog that it opens

// 0x0000000140165050
Request_140164DD0* sub_0000000140165050(void* pfnCancel, void* pArg4)
{
    const Size_1405E65F0 tCentre = SizeOf(GetSafeRect()) / 2;
    return sub_0000000140164DD0(tCentre.nWidth, tCentre.nHeight, pfnCancel, pArg4, 1);
}
