
#include <intrin.h>

struct RefCount_140583C40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

extern void* g_0000000141D27938;               // 0x0000000141D27938
extern RefCount_140583C40* g_0000000141D27940;   // 0x0000000141D27940
void sub_0000000140874BB0(void* pValue);   // 0x0000000140874BB0

// When the shared object at 0x141D27938 is set: calls 0x140874BB0 with null, clears the pointer and its reference
// count at 0x141D27940, and drops that reference.
// 0x0000000140583C40
void sub_0000000140583C40()
{
    if (g_0000000141D27938)
    {
        sub_0000000140874BB0(nullptr);
        RefCount_140583C40* pRep = g_0000000141D27940;
        g_0000000141D27938 = nullptr;
        g_0000000141D27940 = nullptr;
        if (pRep)
        {
            if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
            {
                pRep->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRep->DeleteThis();
            }
        }
    }
}
