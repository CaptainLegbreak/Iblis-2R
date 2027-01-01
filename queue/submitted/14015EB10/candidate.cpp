// Opens the question with two answers, unless it is open.
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
extern "C" void* memcpy(void*, const void*, unsigned long long);   // 0x00000001414E2EA0

// One line of a dialog.
struct DialogLine_140164DD0
{
    char szText[0x78];                      // 0x00
    int n78;                                // 0x78
    int n7C;                                // 0x7C
    void* pfnAction;                        // 0x80
    int n88;                                // 0x88
};
struct Request_140164DD0
{
    char pad00[0x18];
    int nActions;                           // 0x18
    int nLines;                             // 0x1C
    char pad20[0x10];
    DialogLine_140164DD0 aLines[10];        // 0x30
};
Request_140164DD0* sub_0000000140164DD0(int nX, int nY, void* pfnCancel, void* pArg4, int nFlag);   // 0x0000000140164DD0
// iblis: differs it returns the dialog that it opens
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
extern void* g_00000001419018F8;   // 0x00000001419018F8

inline const char* GetText(unsigned short wKey)
{
    return static_cast<const char*>(sub_0000000140477C70(wKey, g_00000001419018F8));
}
// Copies as much of a text as fits, and ends it.
__forceinline void CopyText(char* szOut, const char* szText, unsigned long long nMax)
{
    const unsigned long long nText = strlen(szText);
    const unsigned long long nLength = nText < nMax ? nText : nMax;
    memcpy(szOut, szText, nLength);
    szOut[nLength] = 0;
}
// Adds a line to a dialog; a line with an action can be chosen.
__forceinline void AddLine(Request_140164DD0* pDialog, const char* szText, int n7C, int n78, void* pfnAction, int bAction)
{
    const int n = pDialog->nLines++;
    pDialog->aLines[n].n78 = n78;
    pDialog->aLines[n].n7C = n7C;
    pDialog->aLines[n].pfnAction = pfnAction;
    pDialog->aLines[n].n88 = bAction;
    CopyText(pDialog->aLines[n].szText, szText, 0x77);
    pDialog->aLines[n].szText[0x77] = 0;
    if (bAction)
        ++pDialog->nActions;
}
struct UI
{
    char pad00[0xB9];
    bool bEnabled;                               // 0xB9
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
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern float g_0000000141DEF328;   // 0x0000000141DEF328

__forceinline Rect_1405E65F0 GetScaledRect() { return Rect_1405E65F0(sub_00000001405E6500()); }
__forceinline Rect_1405E65F0 GetSafeRect() { return g_0000000141E076A8 ? GetScaledRect() : Rect_1405E65F0(); }
__forceinline Size_1405E65F0 SizeOf(const Rect_1405E65F0& t) { return t.tSize; }
__forceinline Request_140164DD0* OpenCentred(void* pfnCancel, void* pArg4)
{
    const Size_1405E65F0 tCentre = SizeOf(GetSafeRect()) / 2;
    return sub_0000000140164DD0(tCentre.nWidth, tCentre.nHeight, pfnCancel, pArg4, 1);
}

__forceinline bool IsHD()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}
extern void* g_0000000141DEBE40;   // 0x0000000141DEBE40
void sub_000000014015EB00();   // 0x000000014015EB00
void sub_000000014015E9E0();   // 0x000000014015E9E0

// 0x000000014015EB10
bool sub_000000014015EB10()
{
    if (g_0000000141DEBE40)
        return false;
    if (g_0000000141DCF25F)
        g_0000000141DEBE40 = OpenCentred(sub_000000014015EB00, sub_000000014015EB00);
    else if (IsHD())
        g_0000000141DEBE40 = OpenCentred(sub_000000014015EB00, sub_000000014015EB00);
    else
        g_0000000141DEBE40 = sub_0000000140164DD0(320, 100, sub_000000014015EB00, sub_000000014015EB00, 1);
    Request_140164DD0* const pDialog = static_cast<Request_140164DD0*>(g_0000000141DEBE40);
    AddLine(pDialog, GetText(0xFCA), 0, 1, nullptr, 0);
    AddLine(pDialog, GetText(0xD49), 0, 1, sub_000000014015E9E0, 1);
    AddLine(pDialog, GetText(0xD48), 0, 1, sub_000000014015EB00, 1);
    return true;
}
