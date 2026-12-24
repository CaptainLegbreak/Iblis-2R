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

// A string with an inline buffer of N bytes; a negative capacity marks the inline buffer.
template <int N>
struct String_14050F2E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[N];                        // 0x18

    ~String_14050F2E0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

class RefCount_14050F2E0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

// A shared reference: the object and its control block.
struct SharedRef_14050F2E0
{
    void* pObject;                          // 0x00
    RefCount_14050F2E0* pRefCount;          // 0x08

    ~SharedRef_14050F2E0()
    {
        RefCount_14050F2E0* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

// The same reference with the release written as two `== 1` tests.
struct SharedPtr_14050F2E0
{
    void* pObject;                          // 0x00
    RefCount_14050F2E0* pRefCount;          // 0x08

    ~SharedPtr_14050F2E0()
    {
        RefCount_14050F2E0* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct Owner_14050F2E0
{
    char unk0x00[0x08];
    String_14050F2E0<0xA0> tFirst;          // 0x008
    String_14050F2E0<0x40> tSecond;         // 0x0C0
    String_14050F2E0<0x80> tThird;          // 0x118
    String_14050F2E0<0xA0> tFourth;         // 0x1B0
    SharedRef_14050F2E0 tRef;               // 0x268
    SharedPtr_14050F2E0 tPtr;               // 0x278

    ~Owner_14050F2E0();
};

// Destroys the members in reverse order: the two shared references, then the four strings.
// 0x000000014050F2E0
Owner_14050F2E0::~Owner_14050F2E0()
{
}
