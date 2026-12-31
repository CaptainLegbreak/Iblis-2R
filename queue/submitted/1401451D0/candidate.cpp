// The box at a character with two choices: accept or decline.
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
    bool bFlag;                             // 0x08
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

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
bool sub_0000000140144A60(D2CoordStrc* pCoords);   // 0x0000000140144A60
bool sub_00000001401442F0(void* pUnused);   // 0x00000001401442F0
bool sub_0000000140144410(void* pUnused);   // 0x0000000140144410
bool sub_0000000140144890(void* pUnused);   // 0x0000000140144890
extern void* g_0000000141DEBD50;   // 0x0000000141DEBD50

__forceinline Request_140164DD0* OpenAtCharacter(void* pfnCancel, void* pArg4)
{
    D2CoordStrc tPlace = { 0, 0 };
    sub_0000000140144A60(&tPlace);
    return sub_0000000140164DD0(tPlace.nX, tPlace.nY, pfnCancel, pArg4, 0);
}
inline Request_140164DD0* GetDialog() { return static_cast<Request_140164DD0*>(g_0000000141DEBD50); }

// 0x00000001401451D0
void sub_00000001401451D0()
{
    g_0000000141DEBD50 = OpenAtCharacter(reinterpret_cast<void*>(sub_00000001401442F0), reinterpret_cast<void*>(sub_0000000140144410));
    GetDialog()->bFlag = true;
    AddLine(GetDialog(), GetText(0x2BA0), 4, 1, nullptr, 0);
    AddLine(GetDialog(), GetText(0xD49), 0, 1, reinterpret_cast<void*>(sub_0000000140144890), 1);
    AddLine(GetDialog(), GetText(0xD48), 0, 1, reinterpret_cast<void*>(sub_00000001401442F0), 1);
}
