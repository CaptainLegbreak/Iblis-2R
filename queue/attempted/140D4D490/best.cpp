#include "D2R/BlzString.h"
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140D4D490
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140D4D490
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D4D490* pMessage);
};

struct UI
{
    char pad0[0xB8];
    bool bDirty;                                // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910


inline void Send(Event_140D4D490* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140D4D490*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pMessage->pData);
}

extern unsigned char g_0000000141F64C1C;   // 0x0000000141F64C1C
extern bool g_0000000141F64C17;   // 0x0000000141F64C17
extern bool g_0000000141EF690E;   // 0x0000000141EF690E

struct sub_000000014005CBF0_Handle;
void sub_000000014005CBF0(sub_000000014005CBF0_Handle* pThis);   // 0x000000014005CBF0
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct AnimationName_140D4D490
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
    AnimationName_140D4D490(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    ~AnimationName_140D4D490() { sub_000000014005CBF0(reinterpret_cast<sub_000000014005CBF0_Handle*>(this)); }
};
struct Animator_1404E1A40;
void sub_00000001404E1A40(Animator_1404E1A40* pAnimator, const AnimationName_140D4D490* pName, bool bLoop);   // 0x00000001404E1A40

struct CharacterSlot_140D4D490
{
    void* pVtbl;                                // 0x00
    const char* szName;                         // 0x08
    char pad010[0x558 - 0x10];
    char tAnimator[0x13FC - 0x558];             // 0x558
    int nState;                                 // 0x13FC
};

// Deselects a character slot on the character select screen: marks the UI dirty, plays the from-selected animation
// and tells the character create screen that the slot was unselected.
// 0x0000000140D4D490
void sub_0000000140D4D490(CharacterSlot_140D4D490* pSlot)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->bDirty = true;
    unsigned char bValue = g_0000000141F64C1C;
    bool bWasSelecting = pSlot->nState == 1;
    pSlot->nState = 3;
    g_0000000141F64C1C = bWasSelecting ? 0 : bValue;
    g_0000000141F64C17 = true;
    g_0000000141EF690E = true;
    static AnimationName_140D4D490 s_aAnimations[4] = {
        AnimationName_140D4D490("CharSel_Unselected", 18),
        AnimationName_140D4D490("CharSel_ToSelected", 18),
        AnimationName_140D4D490("CharSel_Selected", 16),
        AnimationName_140D4D490("CharSel_FromSelected", 20),
    };
    sub_00000001404E1A40((Animator_1404E1A40*)pSlot->tAnimator, &s_aAnimations[3], false);
    auto nEvent = sub_00000001400649B0("nselect", 0xaf64084c86023750ull);
    auto nManager = sub_00000001400649B0("haracterCreate", 0xaf63fe4c86022652ull);
    Event_140D4D490 tEvent;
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
