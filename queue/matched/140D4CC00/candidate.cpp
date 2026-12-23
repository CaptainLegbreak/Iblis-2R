#include "D2R/BlzString.h"
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140D4CC00
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140D4CC00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D4CC00* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910


inline void Send(Event_140D4CC00* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140D4CC00*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pMessage->pData);
}

extern unsigned char g_0000000141F64C1C;   // 0x0000000141F64C1C
extern bool g_0000000141F64C17;   // 0x0000000141F64C17

struct Key_140D495B0
{
    const char* pText;
    unsigned long long nLength;
};
extern void* g_0000000141D23C20;   // 0x0000000141D23C20
// iblis: differs the name being looked up, text then length
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Name_140D4CC00
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
    Name_140D4CC00(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    ~Name_140D4CC00() { if (!(nCapacity & 0x8000000000000000ull)) { char* pText = pData; D2_GetAllocator()->Free(pText); } }
};

inline int CompareText_140D4CC00(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
{
    unsigned long long n = nB >= nA ? nA : nB;
    if (n != 0)
    {
        int nResult = memcmp(pA, pB, n);
        if (nResult != 0)
            return nResult;
    }
    return (int)(nA - nB);
}

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Refresh();
};
struct Owner_140D4CE10
{
    void* pVtbl;                                // 0x00
    const char* szName;                         // 0x08
    unsigned long long nNameLength;             // 0x10
    char unk0x18[0x58 - 0x18];
    Widget** ppItems;                        // 0x58
    unsigned long long nCount;               // 0x60
};
void sub_0000000140D4CE70(Owner_140D4CE10* pOwner, int nFlags);   // 0x0000000140D4CE70

// The mouse left a character slot: clears the hover state, and when the slot is the selected character it shows it
// as selected again and tells the character create screen it is hovered. Then it refreshes the slot's children.
// 0x0000000140D4CC00
void sub_0000000140D4CC00(Owner_140D4CE10* pSlot)
{
    g_0000000141F64C1C = 0;
    g_0000000141F64C17 = false;
    sub_0000000140D4CE70(pSlot, 0);
    bool bSelected;
    {
        Name_140D4CC00 tSelected((*(Key_140D495B0*)&g_0000000141D23C20).pText, (*(Key_140D495B0*)&g_0000000141D23C20).nLength);
        bSelected = tSelected.nSize != 0;
    }
    if (bSelected)
    {
        Name_140D4CC00 tSelected((*(Key_140D495B0*)&g_0000000141D23C20).pText, (*(Key_140D495B0*)&g_0000000141D23C20).nLength);
        if (CompareText_140D4CC00(tSelected.pData, tSelected.nSize, pSlot->szName, pSlot->nNameLength) == 0)
        {
            sub_0000000140D4CE70(pSlot, 2);
            auto nEvent = sub_00000001400649B0("over", 0xaf64054c86023237ull);
            auto nManager = sub_00000001400649B0("haracterCreate", 0xaf63fe4c86022652ull);
            Event_140D4CC00 tEvent;
            tEvent.pData = nullptr;
            tEvent.bFlag = true;
            tEvent.nManager = nManager;
            tEvent.nEvent = nEvent;
            if (pSlot->szName)
            {
                sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), pSlot->szName, strlen(pSlot->szName) + 1);
                tEvent.bFlag = true;
            }
            Send(&tEvent);
        }
    }
    Widget** ppEnd = pSlot->ppItems + pSlot->nCount;
    for (Widget** ppChild = pSlot->ppItems; ppChild != ppEnd; ++ppChild)
    {
        if (*((bool*)*ppChild + 0x50))
            (*ppChild)->Refresh();
    }
}
