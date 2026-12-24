#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Member_14006EFD0
{
    char aData[0x10];

    ~Member_14006EFD0();   // 0x0000000140077120
};
struct Registry_1412D66C0;
void sub_00000001412D66C0(Registry_1412D66C0* pThis, unsigned long long nKey);   // 0x00000001412D66C0

extern const char g_000000014170DBB8[];   // 0x000000014170DBB8
extern const char g_000000014170DC58[];   // 0x000000014170DC58
extern const char g_000000014169E900[];   // 0x000000014169E900
extern const char g_000000014169E980[];   // 0x000000014169E980

// An array whose capacity is negative while its storage is not owned.
struct Array_1412D4860
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~Array_1412D4860()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct RefCount_1412D4860
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

// A shared pointer: the object and its reference counts.
struct Shared_1412D4860
{
    void* pObject;                          // 0x00
    RefCount_1412D4860* pRep;               // 0x08

    void Reset()
    {
        RefCount_1412D4860* pRepCopy = pRep;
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
    ~Shared_1412D4860()
    {
        RefCount_1412D4860* pRepCopy = pRep;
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

struct ListenerBase_1412D4860
{
    const void* pVtbl;                      // 0x00

    ~ListenerBase_1412D4860() { pVtbl = g_000000014169E900; }
};
struct Listener_1412D4860 : ListenerBase_1412D4860
{
    void* p08;                              // 0x08
    Member_14006EFD0 tMember;               // 0x10
};
struct OwnerBase_1412D4860
{
    const void* pVtbl;                      // 0x00

    ~OwnerBase_1412D4860() { pVtbl = g_000000014169E980; }
};
struct Owner_1412D4860 : OwnerBase_1412D4860
{
    const void* pVtbl08;                    // 0x08
    char pad10[0x30 - 0x10];
    Array_1412D4860 tFirst;                 // 0x30
    Array_1412D4860 tSecond;                // 0x48
    char pad60[0x68 - 0x60];
    Shared_1412D4860 tFirstRef;             // 0x68
    Shared_1412D4860 tSecondRef;            // 0x78
    Shared_1412D4860 tThirdRef;             // 0x88
    char pad98[0xA0 - 0x98];
    Listener_1412D4860 tListener;           // 0xA0
    char padC0[0xD8 - 0xC0];
    Registry_1412D66C0* pRegistry;          // 0xD0

    ~Owner_1412D4860();
};

// Destructor: lets go of the second reference, takes this object out of the registry (its key is the address of the
// second base), then destroys the members.
// 0x00000001412D4860
Owner_1412D4860::~Owner_1412D4860()
{
    pVtbl = g_000000014170DBB8;
    pVtbl08 = g_000000014170DC58;
    if (tSecondRef.pObject)
        tSecondRef.Reset();
    sub_00000001412D66C0(pRegistry, reinterpret_cast<unsigned long long>(&pVtbl08));
}
