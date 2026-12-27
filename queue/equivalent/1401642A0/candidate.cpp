// iblis: std:c++17
#include "D2R/Allocator.h"

// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
extern char g_0000000141998D18[];   // 0x0000000141998D18

struct Event_1401642A0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
    Event_1401642A0(unsigned long long nEventHash, unsigned long long nManagerHash)
    {
        pData = nullptr;
        bFlag = true;
        nManager = nManagerHash;
        nEvent = nEventHash;
    }
    ~Event_1401642A0()
    {
        if (pData)
            reinterpret_cast<IAllocator*>(g_0000000141998D18)->Free(pData);
    }
};

struct EnumType_0000000140122310
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_0000000140122310* pBase;           // 0x10
};
EnumType_0000000140122310* sub_00000001401AFFE0();   // 0x00000001401AFFE0

struct D2Object140CB0CD0Strc;
void* UI_FindDescendantByName(D2Object140CB0CD0Strc*, const char*);   // 0x00000001405F7C10

struct HealthBar_1401642A0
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
    virtual EnumType_0000000140122310* GetType();
    char unk0x08[0x52 - 0x08];
    bool bEmpty;                                // 0x52
    char unk0x53[0x70 - 0x53];
    int nPercent;                               // 0x70
};

__forceinline HealthBar_1401642A0* FindBar_1401642A0(void* pParent)
{
    HealthBar_1401642A0* pBar = (HealthBar_1401642A0*)UI_FindDescendantByName((D2Object140CB0CD0Strc*)pParent, "Health");
    if (!pBar)
        return nullptr;
    EnumType_0000000140122310* pWanted = sub_00000001401AFFE0();
    for (EnumType_0000000140122310* pType = pBar->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return pBar;
    }
    return nullptr;
}

struct MonsterHealth_1401642A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401642A0* pMessage);
    char unk0x08[0x168 - 0x08];
    int nScreenHealth;                          // 0x168
    int nTargetHealth;                          // 0x16C
    void Refresh();
};

// Reads the health percentages from the target-attached and screen-anchored health bars (or from the panel's own bar
// when it has neither), then clears the monster health info.
// 0x00000001401642A0
void MonsterHealth_1401642A0::Refresh()
{
    void* pTarget = UI_FindDescendantByName((D2Object140CB0CD0Strc*)this, "TargetAttached");
    if (pTarget)
    {
        HealthBar_1401642A0* pBar = FindBar_1401642A0(pTarget);
        if (pBar)
            nTargetHealth = pBar->bEmpty ? 0 : pBar->nPercent;
    }
    void* pScreen = UI_FindDescendantByName((D2Object140CB0CD0Strc*)this, "ScreenAnchored");
    if (pScreen)
    {
        HealthBar_1401642A0* pBar = FindBar_1401642A0(pScreen);
        if (pBar)
            nScreenHealth = pBar->bEmpty ? 0 : pBar->nPercent;
    }
    if (!pTarget && !pScreen)
    {
        HealthBar_1401642A0* pBar = FindBar_1401642A0(this);
        if (pBar)
            nTargetHealth = pBar->bEmpty ? 0 : pBar->nPercent;
    }
    Send(&Event_1401642A0(HashName("ClearInfo"), HashName("MonsterHealth")));
}
