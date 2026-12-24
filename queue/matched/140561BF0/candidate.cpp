// The control block of a make_shared object destroys the object it holds: its shared member, then the member at
// 0x58, then the base part.

#include <intrin.h>

struct RefCount_140561BF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_140561BF0
{
    void* pObject;
    RefCount_140561BF0* pRep;

    void Release()
    {
        RefCount_140561BF0* pCount = pRep;
        if (pCount)
        {
            const long nUses = _InterlockedExchangeAdd(&pCount->nUses, -1);
            if (nUses == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};

struct Object_140561BF0;
void sub_0000000140061370(Object_140561BF0* pThis);   // 0x0000000140061370
// iblis: differs the majority declares (char* pThis, void* p2, void* p3, void* p4)

struct Object_140561BF0
{
    char aBase[0x108];              // 0x00
    SharedPtr_140561BF0 tShared;          // 0x108

    void Destroy()
    {
        tShared.Release();
        sub_0000000140061370(this);
    }
};

struct Block_140561BF0
{
    void* pVtbl;                    // 0x00
    Object_140561BF0 tObject;       // 0x08
};

// 0x0000000140561BF0
void sub_0000000140561BF0(Block_140561BF0* pBlock)
{
    pBlock->tObject.Destroy();
}
