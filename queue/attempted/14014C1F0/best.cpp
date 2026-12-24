struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
// iblis: differs the map and the unread argument are only passed on here, their classes are not needed
extern void* g_0000000141DEBD38;   // 0x0000000141DEBD38

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

typedef void (*DialogFn_14014C1F0)();
struct DialogLine_14014C1F0
{
    char szText[0x78];                      // 0x00
    int nColor;                             // 0x78
    int nAlign;                             // 0x7C
    DialogFn_14014C1F0 pfnSelect;           // 0x80
    int bSelectable;                        // 0x88
};
struct Dialog_14014C1F0
{
    char pad00[8];
    bool bCtrlState;                        // 0x08
    char pad09[0x18 - 0x09];
    int nSelectable;                        // 0x18
    int nLines;                             // 0x1C
    char pad20[0x30 - 0x20];
    DialogLine_14014C1F0 aLines[1];         // 0x30
};
Dialog_14014C1F0* sub_0000000140164EE0(DialogFn_14014C1F0 pfnReturn);   // 0x0000000140164EE0
// iblis: differs the dialog is returned in rax and only the return callback is read here
void sub_0000000140148470();   // 0x0000000140148470
const char* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
extern void* g_00000001419018F8;   // 0x00000001419018F8
extern Dialog_14014C1F0* g_0000000141DEBD30;   // 0x0000000141DEBD30
extern unsigned char g_0000000141DEBD6E;   // 0x0000000141DEBD6E
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
void sub_0000000140166740();   // 0x0000000140166740
struct Npc_14014C1F0 { int nType; int nClassId; };
Npc_14014C1F0* sub_0000000140067470();   // 0x0000000140067470
struct Hirelings_14014C1F0
{
    char pad000[0x484];
    int nState484;                          // 0x484
    char pad488[0x4CC - 0x488];
    int nState4CC;                          // 0x4CC
    char pad4D0[0x514 - 0x4D0];
    int nState514;                          // 0x514
    char pad518[0x55C - 0x518];
    int nState55C;                          // 0x55C
    char pad560[0xAB4 - 0x560];
    int nStateAB4;                          // 0xAB4
};
extern Hirelings_14014C1F0* g_0000000141D25618;   // 0x0000000141D25618
void sub_0000000140147D10();   // 0x0000000140147D10

static __forceinline void Drop(void*& pHandle)
{
    if (pHandle)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nValue = 0;
        sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
        pHandle = nullptr;
    }
}

static __forceinline void AddTextLine(Dialog_14014C1F0* pDialog, const char* szText, int nColor, int nAlign, DialogFn_14014C1F0 pfnSelect, int bSelectable)
{
    unsigned long long nLength = strlen(szText);
    unsigned long long nCopy = 0x77;
    if (nLength < 0x77)
        nCopy = nLength;
    DialogLine_14014C1F0* pLine = &pDialog->aLines[pDialog->nLines++];
    pLine->nColor = nColor;
    pLine->nAlign = nAlign;
    pLine->pfnSelect = pfnSelect;
    pLine->bSelectable = bSelectable;
    memcpy(pLine->szText, szText, nCopy);
    pLine->szText[nCopy] = 0;
    pLine->szText[0x77] = 0;
    if (bSelectable)
        ++pDialog->nSelectable;
}

// NPCMENU_OpenNpcMenu: answers the server's reply to a menu request, with an error line and an OK line, or refreshes the menu.
// 0x000000014014C1F0
void sub_000000014014C1F0()
{
    Drop(g_0000000141DEBD38);

    const unsigned char nType = g_0000000141DEBD6E;
    if (nType != 5)
    {
        if (nType != 6 && nType != 3)
        {
            unsigned short nStringId;
            switch (nType)
            {
            case 15:
                nStringId = 0xD23;
                break;
            case 16:
                nStringId = 0xD1D;
                break;
            case 12:
                nStringId = 0xD22;
                break;
            case 10:
                nStringId = 0xD1C;
                break;
            case 11:
                nStringId = 0xD20;
                break;
            case 7:
            case 8:
                nStringId = 0xD1E;
                break;
            default:
                nStringId = 0xD21;
                break;
            }

            g_0000000141DEBC34 = 9;
            g_0000000141DEBD30 = sub_0000000140164EE0(sub_0000000140148470);
            g_0000000141DEBD30->bCtrlState = true;
            AddTextLine(g_0000000141DEBD30, sub_0000000140477C70(nStringId, g_00000001419018F8), 1, 1, nullptr, 0);
            AddTextLine(g_0000000141DEBD30, sub_0000000140477C70(0xD4B, g_00000001419018F8), 1, 0, sub_0000000140148470, 1);
            return;
        }
    }
    else
    {
        sub_0000000140166740();
    }

    if (Npc_14014C1F0* pNpc = sub_0000000140067470())
    {
        switch (pNpc->nClassId)
        {
        case 0xF4:
        case 0xF5:
        case 0xF6:
        case 0x109:
        case 0x208:
            g_0000000141D25618->nState484 = 2;
            g_0000000141D25618->nState4CC = 2;
            g_0000000141D25618->nState514 = 2;
            g_0000000141D25618->nState55C = 2;
            g_0000000141D25618->nStateAB4 = 2;
            break;
        }
    }
    sub_0000000140067470();
    sub_0000000140147D10();
}
