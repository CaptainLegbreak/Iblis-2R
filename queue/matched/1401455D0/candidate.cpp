// The quest dialog: sends the choice, then opens a box at the character that waits for the answer.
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
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
bool sub_00000001401455C0();   // 0x00000001401455C0

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
bool sub_0000000140144A60(D2CoordStrc* pCoords);   // 0x0000000140144A60
void sub_00000001401453F0();   // 0x00000001401453F0
// iblis: differs its parameter is not used, and this caller sets no register for it
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50

extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern unsigned short g_000000014189D814;   // 0x000000014189D814
extern int g_0000000141C813C0;   // 0x0000000141C813C0
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern void* g_0000000141DEBD38;   // 0x0000000141DEBD38
extern unsigned int g_0000000141DEBD18;   // 0x0000000141DEBD18
extern unsigned int g_0000000141DEBD1C;   // 0x0000000141DEBD1C

#pragma pack(push, 1)
struct Packet_1401455D0
{
    unsigned char nId;                      // 0x00
    int nUnitId;                            // 0x01
    int n05;                                // 0x05
    int n09;                                // 0x09
};
#pragma pack(pop)

// Tells the server what was chosen.
__forceinline void SendChoice()
{
    Packet_1401455D0 tPacket;
    tPacket.nId = 0x52;
    tPacket.nUnitId = g_0000000141DEBCEC;
    tPacket.n05 = g_000000014189D814;
    tPacket.n09 = g_0000000141C813C0;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}
__forceinline Request_140164DD0* OpenAtCharacter(void* pfnCancel)
{
    D2CoordStrc tPlace = { 0, 0 };
    sub_0000000140144A60(&tPlace);
    return sub_0000000140164DD0(tPlace.nX, tPlace.nY, pfnCancel, nullptr, 0);
}

// 0x00000001401455D0
bool sub_00000001401455D0()
{
    sub_00000001401453F0();
    SendChoice();
    g_0000000141DEBC34 = 7;
    g_0000000141DEBD38 = OpenAtCharacter(reinterpret_cast<void*>(sub_00000001401455C0));
    g_0000000141DEBD18 = GetTickCount() + 60000;
    g_0000000141DEBD1C = 0;
    AddLine(static_cast<Request_140164DD0*>(g_0000000141DEBD38), GetText(0xD19), 0, 1, nullptr, 0);
    return true;
}
