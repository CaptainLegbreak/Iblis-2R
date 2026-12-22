#include "D2R/BlzString.h"
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140D4D250
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140D4D250
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D4D250* pMessage);
};

struct UI
{
    char pad0[0xB8];
    bool pending;                               // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910


inline void Send(Event_140D4D250* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140D4D250*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pMessage->pData);
}

extern unsigned char g_0000000141F64C1C;   // 0x0000000141F64C1C
extern unsigned char g_0000000141F64C17;   // 0x0000000141F64C17
extern bool g_0000000141EF690E;   // 0x0000000141EF690E

struct sub_000000014005CBF0_Handle;
void sub_000000014005CBF0(sub_000000014005CBF0_Handle* pThis);   // 0x000000014005CBF0
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct AnimationName_140D4D250
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
    AnimationName_140D4D250(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    ~AnimationName_140D4D250() { sub_000000014005CBF0(reinterpret_cast<sub_000000014005CBF0_Handle*>(this)); }
};
struct Animator_1404E1A40;
void sub_00000001404E1A40(Animator_1404E1A40* pAnimator, const AnimationName_140D4D250* pName, bool bLoop);   // 0x00000001404E1A40

extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_00000001419E95C0;   // 0x00000001419E95C0
extern float g_00000001419E95C8;   // 0x00000001419E95C8
struct Mode_140D4D250
{
    int nKind;                                  // 0x00
    char pad04[0x14];
};
extern Mode_140D4D250 g_00000001419E9DF0[8];   // 0x00000001419E9DF0
void sub_0000000140160F80();   // 0x0000000140160F80

struct CharacterSlot_140D4D250
{
    void* pVtbl;                                // 0x00
    const char* szName;                         // 0x08
    char pad010[0x558 - 0x10];
    char tAnimator[0x13FC - 0x558];             // 0x558
    int nState;                                 // 0x13FC
};

__forceinline void SendSelect_140D4D250(const CharacterSlot_140D4D250* pSlot)
{
    auto nEvent = sub_00000001400649B0("elect", 0xaf640e4c86024182ull);
    auto nManager = sub_00000001400649B0("haracterCreate", 0xaf63fe4c86022652ull);
    Event_140D4D250 tEvent;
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

// Selects a character slot on the character select screen: leaves the current cursor mode, tells the character
// create screen which character was selected, marks the UI pending and plays the to-selected animation.
// 0x0000000140D4D250
void sub_0000000140D4D250(CharacterSlot_140D4D250* pSlot)
{
    if (g_0000000141EDADCC)
    {
        int nMode = g_00000001419E95C0;
        if (nMode != 4 && g_00000001419E9DF0[nMode].nKind != 4)
        {
            g_00000001419E95C8 = 0.0f;
            g_00000001419E95C0 = 7;
            if (!g_0000000141EBE4B7)
                *(volatile int*)&g_00000001419E95C0 = 4;
            sub_0000000140160F80();
        }
    }
    SendSelect_140D4D250(pSlot);
    if (g_0000000141EF6910)
        g_0000000141EF6910->pending = true;
    g_0000000141F64C17 = pSlot->nState == 3 ? 0 : g_0000000141F64C17;
    pSlot->nState = 1;
    g_0000000141F64C1C = 1;
    g_0000000141EF690E = true;
    static AnimationName_140D4D250 s_aAnimations[4] = {
        AnimationName_140D4D250("CharSel_Unselected", 18),
        AnimationName_140D4D250("CharSel_ToSelected", 18),
        AnimationName_140D4D250("CharSel_Selected", 16),
        AnimationName_140D4D250("CharSel_FromSelected", 20),
    };
    sub_00000001404E1A40((Animator_1404E1A40*)pSlot->tAnimator, &s_aAnimations[1], false);
}
