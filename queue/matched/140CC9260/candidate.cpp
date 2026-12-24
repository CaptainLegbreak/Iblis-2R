#include "D2R/Allocator.h"
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140CC9260
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CC9260
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CC9260* pMessage);
};

struct Focus_140CC9260
{
    char pad0x00[0x178];
    void* pHovered;                         // 0x178
    char pad0x180[0x10];
    void* pFocused;                         // 0x190
};
struct UI
{
    void** table;
    char pad[0xC8];
    Focus_140CC9260* group;                 // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8


inline void Send(Event_140CC9260* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CC9260*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
};
struct Panel_1404955D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
};
bool sub_00000001404955D0(Panel_1404955D0* pThis);   // 0x00000001404955D0
void sub_00000001405864F0(unsigned int nGroup, float fValue);   // 0x00000001405864F0

struct Owner_140CC9090
{
    void* pVtbl;                                // 0x00
    const char* szName;                         // 0x08
    char unk0x10[0x50 - 0x10];
    bool bActive;                               // 0x50
    char unk0x51[7];
    Widget** ppItems;                           // 0x58
    unsigned long long nCount;                  // 0x60
    char unk0x68[0x558 - 0x68];
    Panel_1404955D0 aRoot;                  // 0x558
    char unk0x560[0x13A8 - 0x560];
    unsigned int nShadowGroup;                  // 0x13A8
    unsigned int aGroups[16];                   // 0x13AC
    char unk0x13EC[0x13F8 - 0x13EC];
    float fAlpha;                               // 0x13F8
    int nState;                                 // 0x13FC
    bool bHovered;                              // 0x1400
};
void sub_0000000140CC90F0(Owner_140CC9090* pOwner, int nFlags);   // 0x0000000140CC90F0

__forceinline void SendHover_140CC9260(Owner_140CC9090* pSlot, const char* pAction, unsigned long long nSeed)
{
    auto nEvent = sub_000000014005FAB0(pAction, nSeed);
    auto nManager = sub_000000014005FAB0("haracterCreate", 0xaf63fe4c86022652ull);
    Event_140CC9260 tEvent;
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

// Per-frame update of a character slot: finishes its select/deselect animations, fades its model groups in while it is
// hovered, focused or selected, tells the character create screen when the hover starts or ends, then updates its
// children and its animator.
// 0x0000000140CC9260
void sub_0000000140CC9260(Owner_140CC9090* pSlot)
{
    if (pSlot->nState == 1 && sub_00000001404955D0(&pSlot->aRoot))
        sub_0000000140CC90F0(pSlot, 2);
    if (pSlot->nState == 3 && sub_00000001404955D0(&pSlot->aRoot))
        sub_0000000140CC90F0(pSlot, 0);
    Focus_140CC9260* pFocus = g_0000000141E076A8->group;
    bool bHovered;
    float fAlpha;
    if (pFocus->pHovered == pSlot || pFocus->pFocused == pSlot)
    {
        bHovered = true;
        fAlpha = pSlot->fAlpha;
    }
    else
    {
        bHovered = false;
        fAlpha = (unsigned int)(pSlot->nState - 1) <= 1 ? pSlot->fAlpha : 0.0f;
    }
    unsigned int* pGroup = pSlot->aGroups;
    unsigned int* pEnd = pGroup + 16;
    for (; pGroup != pEnd; ++pGroup)
        sub_00000001405864F0(*pGroup, fAlpha);
    sub_00000001405864F0(pSlot->nShadowGroup, fAlpha);
    if (bHovered && !pSlot->bHovered)
    {
        SendHover_140CC9260(pSlot, "over", 0xaf64054c86023237ull);
    }
    else if (!bHovered && pSlot->bHovered)
    {
        SendHover_140CC9260(pSlot, "nhover", 0xaf64084c86023750ull);
    }
    pSlot->bHovered = bHovered;
    if (pSlot->bActive)
    {
        Widget** ppEnd = pSlot->ppItems + pSlot->nCount;
        for (Widget** ppChild = pSlot->ppItems; ppChild != ppEnd; ++ppChild)
        {
            if (*((bool*)*ppChild + 0x50))
                (*ppChild)->Update();
        }
    }
    pSlot->aRoot.Update();
}
