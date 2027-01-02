// Asks whether to have everything repaired, and names the price.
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
    char pad00[8];
    bool b08;                               // 0x08
    char pad09[0xF];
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
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

__forceinline Rect_1405E65F0 GetScaledRect() { return Rect_1405E65F0(sub_00000001405E6500()); }
__forceinline Rect_1405E65F0 GetSafeRect() { return g_0000000141E076A8 ? GetScaledRect() : Rect_1405E65F0(); }
__forceinline Size_1405E65F0 SizeOf(const Rect_1405E65F0& t) { return t.tSize; }
__forceinline Request_140164DD0* OpenCentred(void* pfnCancel, void* pArg4)
{
    const Size_1405E65F0 tCentre = SizeOf(GetSafeRect()) / 2;
    return sub_0000000140164DD0(tCentre.nWidth, tCentre.nHeight, pfnCancel, pArg4, 1);
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-byte inline buffer.
struct String_1400924A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400924A0()
    {
        nSize = 0; pData = aBuffer; pData[0] = 0; nCapacity = 15; bNotOwned = 1;
    }
    __forceinline ~String_1400924A0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0

struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* StrGetStringByKey(const StringView_0000000140077380& tKey);   // 0x0000000140477D70

template<unsigned long long N> __forceinline const char* FindText(const char (&szKey)[N])
{
    const StringView_0000000140077380 tKey = { szKey, N - 1 };
    return StrGetStringByKey(tKey);
}
extern Request_140164DD0* g_0000000141DEBD28;   // 0x0000000141DEBD28
// iblis: differs the one dialog pointer, with the type of what it points to
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern int g_0000000141DEBD68;   // 0x0000000141DEBD68
extern char g_0000000141DEBC08[];   // 0x0000000141DEBC08
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
Request_140164DD0* sub_0000000140164EE0(void* pfnCancel);   // 0x0000000140164EE0
int sub_000000014014F280(char* szBuffer, const char* szFormat, ...);   // 0x000000014014F280
bool sub_000000014014CBB0(bool bValue);   // 0x000000014014CBB0
bool sub_000000014014D720(bool bMode);   // 0x000000014014D720

// 0x000000014014D790
void sub_000000014014D790()
{
    if (g_0000000141DEBD28)
        return;
    SOUNDINST_PlaySound(1, nullptr, nullptr, nullptr, false);
    g_0000000141DEBC34 = 3;
    if (g_0000000141DCF25F)
        g_0000000141DEBD28 = OpenCentred(sub_000000014014CBB0, nullptr);
    else
        g_0000000141DEBD28 = sub_0000000140164EE0(sub_000000014014CBB0);
    g_0000000141DEBD28->b08 = true;
    const int nPrice = g_0000000141DEBD68;
    sub_000000014014F280(g_0000000141DEBC08, "%d", nPrice);
    String_1400924A0 sText;
    sub_0000000140084AD0(&sText, FindText("RepairAllConfirmation"), nPrice);
    AddLine(g_0000000141DEBD28, sText.pData, 4, 1, nullptr, 0);
    const char* szText = GetText(0xD10);
    AddLine(g_0000000141DEBD28, szText, 0, 1, sub_000000014014D720, 1);
    szText = GetText(0xD11);
    AddLine(g_0000000141DEBD28, szText, 0, 1, sub_000000014014CBB0, 1);
}
