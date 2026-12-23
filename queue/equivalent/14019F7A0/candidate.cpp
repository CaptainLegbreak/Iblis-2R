// iblis: std:c++17
#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_14019F7A0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
    Event_14019F7A0(unsigned long long nEventHash, unsigned long long nManagerHash)
    {
        pData = nullptr;
        bFlag = true;
        nManager = nManagerHash;
        nEvent = nEventHash;
    }
    ~Event_14019F7A0()
    {
        if (pData)
            reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pData);
    }
};

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_00000001401F2700();   // 0x00000001401F2700

struct D2Object140D33A80Strc;
void* UI_FindDescendantByName(D2Object140D33A80Strc*, const char*);   // 0x0000000140667550

struct HealthBar_14019F7A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_000000014014D5A0* GetType();
    char unk0x08[0x52 - 0x08];
    bool bEmpty;                                // 0x52
    char unk0x53[0x70 - 0x53];
    int nPercent;                               // 0x70
};

__forceinline HealthBar_14019F7A0* FindBar_14019F7A0(void* pParent)
{
    HealthBar_14019F7A0* pBar = (HealthBar_14019F7A0*)UI_FindDescendantByName((D2Object140D33A80Strc*)pParent, "Health");
    if (!pBar)
        return nullptr;
    EnumType_000000014014D5A0* pWanted = sub_00000001401F2700();
    for (EnumType_000000014014D5A0* pType = pBar->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return pBar;
    }
    return nullptr;
}

struct MonsterHealth_14019F7A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14019F7A0* pMessage);
    char unk0x08[0x168 - 0x08];
    int nScreenHealth;                          // 0x168
    int nTargetHealth;                          // 0x16C
    void Refresh();
};

// Reads the health percentages from the target-attached and screen-anchored health bars (or from the panel's own bar
// when it has neither), then clears the monster health info.
// 0x000000014019F7A0
void MonsterHealth_14019F7A0::Refresh()
{
    void* pTarget = UI_FindDescendantByName((D2Object140D33A80Strc*)this, "TargetAttached");
    if (pTarget)
    {
        HealthBar_14019F7A0* pBar = FindBar_14019F7A0(pTarget);
        if (pBar)
            nTargetHealth = pBar->bEmpty ? 0 : pBar->nPercent;
    }
    void* pScreen = UI_FindDescendantByName((D2Object140D33A80Strc*)this, "ScreenAnchored");
    if (pScreen)
    {
        HealthBar_14019F7A0* pBar = FindBar_14019F7A0(pScreen);
        if (pBar)
            nScreenHealth = pBar->bEmpty ? 0 : pBar->nPercent;
    }
    if (!pTarget && !pScreen)
    {
        HealthBar_14019F7A0* pBar = FindBar_14019F7A0(this);
        if (pBar)
            nTargetHealth = pBar->bEmpty ? 0 : pBar->nPercent;
    }
    Send(&Event_14019F7A0(sub_00000001400649B0("learInfo", 0xaf63fe4c86022652ull), sub_00000001400649B0("onsterHealth", 0xaf64004c860229b8ull)));
}
