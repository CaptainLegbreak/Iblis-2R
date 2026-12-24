#include "D2R/BlzString.h"
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
extern char g_0000000141998D18[];   // 0x0000000141998D18

struct Event_140CC94D0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CC94D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CC94D0* pMessage);
};

struct UI
{
    char pad0[0xB8];
    bool pending;                               // 0xB8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8


inline void Send(Event_140CC94D0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CC94D0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141998D18)->Free(pMessage->pData);
}

extern unsigned char g_0000000141E759AC;   // 0x0000000141E759AC
extern unsigned char g_0000000141E759A7;   // 0x0000000141E759A7
extern bool g_0000000141E076A6;   // 0x0000000141E076A6

struct sub_000000014005CC00_Handle;
void sub_000000014005CC00(sub_000000014005CC00_Handle* pThis);   // 0x000000014005CC00
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct AnimationName_140CC94D0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
    AnimationName_140CC94D0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength);
    }
    ~AnimationName_140CC94D0() { sub_000000014005CC00(reinterpret_cast<sub_000000014005CC00_Handle*>(this)); }
};
struct Animator_140495260;
void sub_0000000140495260(Animator_140495260* pAnimator, const AnimationName_140CC94D0* pName, bool bLoop);   // 0x0000000140495260

extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
extern float g_0000000141DEBBB0;   // 0x0000000141DEBBB0
struct Mode_140CC94D0
{
    int nKind;                                  // 0x00
    char pad04[0x14];
};
extern Mode_140CC94D0 g_00000001418FAD80[8];   // 0x00000001418FAD80
void sub_0000000140134D90();   // 0x0000000140134D90

struct CharacterSlot_140CC94D0
{
    void* pVtbl;                                // 0x00
    const char* szName;                         // 0x08
    char pad010[0x558 - 0x10];
    char tAnimator[0x13FC - 0x558];             // 0x558
    int nState;                                 // 0x13FC
};

__forceinline void SendSelect_140CC94D0(const CharacterSlot_140CC94D0* pSlot)
{
    auto nEvent = sub_000000014005FAB0("elect", 0xaf640e4c86024182ull);
    auto nManager = sub_000000014005FAB0("haracterCreate", 0xaf63fe4c86022652ull);
    Event_140CC94D0 tEvent;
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

// Selects a character slot on the character select screen: leaves the current cursor mode, tells the character
// create screen which character was selected, marks the UI pending and plays the to-selected animation.
// 0x0000000140CC94D0
void sub_0000000140CC94D0(CharacterSlot_140CC94D0* pSlot)
{
    if (g_0000000141DEBB2C)
    {
        int nMode = g_0000000141DEBBA8;
        if (nMode != 4 && g_00000001418FAD80[nMode].nKind != 4)
        {
            g_0000000141DEBBB0 = 0.0f;
            g_0000000141DEBBA8 = 7;
            if (!g_0000000141DCF25F)
                *(volatile int*)&g_0000000141DEBBA8 = 4;
            sub_0000000140134D90();
        }
    }
    SendSelect_140CC94D0(pSlot);
    if (g_0000000141E076A8)
        g_0000000141E076A8->pending = true;
    g_0000000141E759A7 = pSlot->nState == 3 ? 0 : g_0000000141E759A7;
    pSlot->nState = 1;
    g_0000000141E759AC = 1;
    g_0000000141E076A6 = true;
    static AnimationName_140CC94D0 s_aAnimations[4] = {
        AnimationName_140CC94D0("CharSel_Unselected", 18),
        AnimationName_140CC94D0("CharSel_ToSelected", 18),
        AnimationName_140CC94D0("CharSel_Selected", 16),
        AnimationName_140CC94D0("CharSel_FromSelected", 20),
    };
    sub_0000000140495260((Animator_140495260*)pSlot->tAnimator, &s_aAnimations[1], false);
}
