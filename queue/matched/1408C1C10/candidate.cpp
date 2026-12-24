extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
#include <new>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Shared_1408C1C10
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Flags_1408C1C10
{
    unsigned char nValue;                   // 0x00
    unsigned char bFirst : 1;               // 0x01
    unsigned char bSecond : 1;

    Flags_1408C1C10() : bFirst(0), bSecond(0) { nValue = 0; }
};

struct State_1408C1C10
{
    void* pData;                            // 0x00
    size_t nSize;                           // 0x08
    int aDefaults[3];                       // 0x10
    char unk1C[0x28 - 0x1C];
    int n28;                                // 0x28
    int unk2C;
    int n30;                                // 0x30
    Flags_1408C1C10 tFlags;                 // 0x34
    unsigned char n36;                      // 0x36
    char unk37;
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    int nMode;                              // 0x50
    char unk54[0x58 - 0x54];
    Shared_1408C1C10* pShared;              // 0x58
    int n60;                                // 0x60
    char unk64[0x68 - 0x64];
    int aLimits[5];                         // 0x68
};

// Resets the state to its defaults: empties the data, restores the default values, drops the shared object (freeing
// it through the free hook when this was the last reference) and restores the limits.
// 0x00000001408C1C10
void sub_00000001408C1C10(State_1408C1C10* pState)
{ State_1408C1C10*& l_pState = pState;
    if (l_pState->nSize)
    {
        l_pState->nSize = 0;
        l_pState->pData = 0;
    }
    l_pState->aDefaults[0] = g_0000000141C48F60;
    l_pState->aDefaults[1] = g_0000000141C48F60;
    l_pState->aDefaults[2] = g_0000000141C48F60;
    l_pState->n28 = 0;
    l_pState->n30 = 0;
    l_pState->p38 = 0;
    l_pState->n36 = 0;
    l_pState->p40 = 0;
    l_pState->p48 = 0;
    Flags_1408C1C10* pFlags = &l_pState->tFlags;
    if (pFlags)
        new (pFlags) Flags_1408C1C10();
    l_pState->nMode = 3;
    Shared_1408C1C10* pShared = l_pState->pShared;
    if (pShared)
    {
        l_pState->pShared = 0;
        if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pShared, 0);
            else
                sub_0000000140771F10(pShared, 0);
        }
    }
    l_pState->n60 = 0;
    l_pState->aLimits[0] = g_0000000141C48F60;
    l_pState->aLimits[1] = g_0000000141C48F60;
    l_pState->aLimits[2] = g_0000000141C48F60;
    l_pState->aLimits[3] = g_0000000141C48F60;
    l_pState->aLimits[4] = g_0000000141C48F60;
}
