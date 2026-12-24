#include "D2R/BlzString.h"
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140CC8E80
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CC8E80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CC8E80* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8


inline void Send(Event_140CC8E80* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CC8E80*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

extern unsigned char g_0000000141E759AC;   // 0x0000000141E759AC
extern bool g_0000000141E759A7;   // 0x0000000141E759A7

struct Key_140CC5830
{
    const char* pText;
    unsigned long long nLength;
};
extern Key_140CC5830 g_0000000141C34A00;   // 0x0000000141C34A00
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Name_140CC8E80
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
    Name_140CC8E80(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength);
    }
    ~Name_140CC8E80() { if (!(nCapacity & 0x8000000000000000ull)) { char* pText = pData; sub_0000000140B3AC60()->Free(pText); } }
};

inline int CompareText_140CC8E80(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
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
struct Owner_140CC9090
{
    void* pVtbl;                                // 0x00
    const char* szName;                         // 0x08
    unsigned long long nNameLength;             // 0x10
    char unk0x18[0x58 - 0x18];
    Widget** ppItems;                        // 0x58
    unsigned long long nCount;               // 0x60
};
void sub_0000000140CC90F0(Owner_140CC9090* pOwner, int nFlags);   // 0x0000000140CC90F0

// The mouse left a character slot: clears the hover state, and when the slot is the selected character it shows it
// as selected again and tells the character create screen it is hovered. Then it refreshes the slot's children.
// 0x0000000140CC8E80
void sub_0000000140CC8E80(Owner_140CC9090* pSlot)
{
    g_0000000141E759AC = 0;
    g_0000000141E759A7 = false;
    sub_0000000140CC90F0(pSlot, 0);
    bool bSelected;
    {
        Name_140CC8E80 tSelected(g_0000000141C34A00.pText, g_0000000141C34A00.nLength);
        bSelected = tSelected.nSize != 0;
    }
    if (bSelected)
    {
        Name_140CC8E80 tSelected(g_0000000141C34A00.pText, g_0000000141C34A00.nLength);
        if (CompareText_140CC8E80(tSelected.pData, tSelected.nSize, pSlot->szName, pSlot->nNameLength) == 0)
        {
            sub_0000000140CC90F0(pSlot, 2);
            auto nEvent = sub_000000014005FAB0("over", 0xaf64054c86023237ull);
            auto nManager = sub_000000014005FAB0("haracterCreate", 0xaf63fe4c86022652ull);
            Event_140CC8E80 tEvent;
            tEvent.pData = nullptr;
            tEvent.bFlag = true;
            tEvent.nManager = nManager;
            tEvent.nEvent = nEvent;
            if (pSlot->szName)
            {
                sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), pSlot->szName, strlen(pSlot->szName) + 1);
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
