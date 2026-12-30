extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
#include <new>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Shared_1408C1D00
{
    virtual void Destroy(int nFlags);
    long nRefs;   // 0x08
};

struct Flags_1408C1D00
{
    unsigned char nValue;                   // 0x00
    unsigned char bFirst : 1;               // 0x01
    unsigned char bSecond : 1;

    Flags_1408C1D00() : bFirst(0), bSecond(0) { nValue = 0; }
};

// The part that starts over with every reset: a mode and a flag, packed so that the limits follow at once.
#pragma pack(push, 4)
struct Mode_1408C1D00
{
    unsigned long long nMode;               // 0x00
    unsigned char bSet : 1;                 // 0x08

    void Reset() { nMode = 0; bSet = 0; }
};
#pragma pack(pop)

struct State_1408C1D00
{
    void* pData;                            // 0x00
    size_t nSize;                           // 0x08
    int aDefaults[3];                       // 0x10
    char unk1C[0xC];
    int n28;                                // 0x28
    int unk2C;
    int n30;                                // 0x30
    Flags_1408C1D00 tFlags;                 // 0x34
    unsigned char n36;                      // 0x36
    char unk37;
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    Shared_1408C1D00* pShared;              // 0x50
    Mode_1408C1D00 tMode;                   // 0x58
    int aLimits[5];                         // 0x64
};

// Resets the state to its defaults: empties the data, restores the default values, drops the shared object (freeing
// it through the free hook when this was the last reference) and restores the limits.
// 0x00000001408C1D00
void sub_00000001408C1D00(State_1408C1D00* pStateIn)
{
    State_1408C1D00*& pState = pStateIn;
    if (pState->nSize)
    {
        pState->nSize = 0;
        pState->pData = 0;
    }
    pState->aDefaults[0] = g_0000000141C48F60;
    pState->aDefaults[1] = g_0000000141C48F60;
    pState->aDefaults[2] = g_0000000141C48F60;
    pState->n28 = 0;
    pState->n30 = 0;
    pState->p38 = 0;
    pState->n36 = 0;
    pState->p40 = 0;
    pState->p48 = 0;
    Flags_1408C1D00* pFlags = &pState->tFlags;
    if (pFlags)
        new (pFlags) Flags_1408C1D00();
    Shared_1408C1D00* pShared = pState->pShared;
    if (pShared)
    {
        pState->pShared = 0;
        if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pShared, 0);
            else
                sub_0000000140771F10(pShared, 0);
        }
    }
    pState->tMode.Reset();
    pState->tMode.nMode = 6;
    pState->aLimits[0] = g_0000000141C48F60;
    pState->aLimits[1] = g_0000000141C48F60;
    pState->aLimits[2] = g_0000000141C48F60;
    pState->aLimits[3] = g_0000000141C48F60;
    pState->aLimits[4] = g_0000000141C48F60;
}
