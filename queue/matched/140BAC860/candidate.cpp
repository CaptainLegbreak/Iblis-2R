// The control block of a make_shared object destroys the object it holds: its shared member, then the member at
// 0x58, then the base part.

#include <intrin.h>

struct RefCount_140BAC860
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_140BAC860
{
    void* pObject;
    RefCount_140BAC860* pRep;

    void Release()
    {
        RefCount_140BAC860* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};

struct Owner_C06F40 { char _unk0x00[0xF0]; };
void sub_0000000140B8C400(Owner_C06F40* pElement);   // 0x0000000140B8C400
struct Object_140BAC860;
void sub_0000000140BAC9B0(Object_140BAC860* pThis);   // 0x0000000140BAC9B0
// iblis: differs the majority declares (char* pThis, void* p2, void* p3, void* p4)

struct Object_140BAC860
{
    char aBase[0x58];               // 0x00
    Owner_C06F40 tMember;                 // 0x58
    SharedPtr_140BAC860 tShared;          // 0x148

    void Destroy()
    {
        tShared.Release();
        sub_0000000140B8C400(&tMember);
        sub_0000000140BAC9B0(this);
    }
};

// 0x0000000140BAC860
void sub_0000000140BAC860(char* pBlock)
{
    reinterpret_cast<Object_140BAC860*>(pBlock + 0x10)->Destroy();
}
