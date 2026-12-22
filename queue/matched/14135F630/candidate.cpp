#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Member_140079D20
{
    char aData[0x10];

    ~Member_140079D20();   // 0x0000000140085E30
};
struct Registry_141361150;
void sub_0000000141361150(Registry_141361150* pThis, unsigned long long nKey);   // 0x0000000141361150

extern const char g_00000001417FB1B8[];   // 0x00000001417FB1B8
extern const char g_00000001417FB258[];   // 0x00000001417FB258
extern const char g_000000014178BF00[];   // 0x000000014178BF00
extern const char g_000000014178BE90[];   // 0x000000014178BE90

// An array whose capacity is negative while its storage is not owned.
struct Array_14135F630
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~Array_14135F630()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct RefCount_14135F630
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

// A shared pointer: the object and its reference counts.
struct Shared_14135F630
{
    void* pObject;                          // 0x00
    RefCount_14135F630* pRep;               // 0x08

    void Reset()
    {
        RefCount_14135F630* pRepCopy = pRep;
        pObject = nullptr;
        pRep = nullptr;
        if (pRepCopy)
        {
            if (_InterlockedExchangeAdd(&pRepCopy->nUses, -1) == 1)
            {
                pRepCopy->Destroy();
                if (_InterlockedExchangeAdd(&pRepCopy->nWeaks, -1) == 1)
                    pRepCopy->DeleteThis();
            }
        }
    }
    ~Shared_14135F630()
    {
        RefCount_14135F630* pRepCopy = pRep;
        if (pRepCopy)
        {
            if (_InterlockedExchangeAdd(&pRepCopy->nUses, -1) == 1)
            {
                pRepCopy->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pRepCopy->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRepCopy->DeleteThis();
            }
        }
    }
};

struct ListenerBase_14135F630
{
    const void* pVtbl;                      // 0x00

    ~ListenerBase_14135F630() { pVtbl = g_000000014178BF00; }
};
struct Listener_14135F630 : ListenerBase_14135F630
{
    void* p08;                              // 0x08
    Member_140079D20 tMember;               // 0x10
};
struct OwnerBase_14135F630
{
    const void* pVtbl;                      // 0x00

    ~OwnerBase_14135F630() { pVtbl = g_000000014178BE90; }
};
struct Owner_14135F630 : OwnerBase_14135F630
{
    const void* pVtbl08;                    // 0x08
    char pad10[0x30 - 0x10];
    Array_14135F630 tFirst;                 // 0x30
    Array_14135F630 tSecond;                // 0x48
    char pad60[0x68 - 0x60];
    Shared_14135F630 tFirstRef;             // 0x68
    Shared_14135F630 tSecondRef;            // 0x78
    Shared_14135F630 tThirdRef;             // 0x88
    char pad98[0xA0 - 0x98];
    Listener_14135F630 tListener;           // 0xA0
    char padC0[0xD0 - 0xC0];
    Registry_141361150* pRegistry;          // 0xD0

    ~Owner_14135F630();
};

// Destructor: lets go of the second reference, takes this object out of the registry (its key is the address of the
// second base), then destroys the members.
// 0x000000014135F630
Owner_14135F630::~Owner_14135F630()
{
    pVtbl = g_00000001417FB1B8;
    pVtbl08 = g_00000001417FB258;
    if (tSecondRef.pObject)
        tSecondRef.Reset();
    sub_0000000141361150(pRegistry, reinterpret_cast<unsigned long long>(&pVtbl08));
}
