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

// A string with an inline buffer of N bytes; a negative capacity marks the inline buffer.
template <int N>
struct String_14057DCF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[N];                        // 0x18

    ~String_14057DCF0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

class RefCount_14057DCF0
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
struct SharedRef_14057DCF0
{
    void* pObject;                          // 0x00
    RefCount_14057DCF0* pRefCount;          // 0x08

    ~SharedRef_14057DCF0()
    {
        RefCount_14057DCF0* pCount = pRefCount;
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
struct SharedPtr_14057DCF0
{
    void* pObject;                          // 0x00
    RefCount_14057DCF0* pRefCount;          // 0x08

    ~SharedPtr_14057DCF0()
    {
        RefCount_14057DCF0* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct Owner_14057DCF0
{
    char unk0x00[0x08];
    String_14057DCF0<0xA0> tFirst;          // 0x008
    String_14057DCF0<0x40> tSecond;         // 0x0C0
    String_14057DCF0<0x80> tThird;          // 0x118
    String_14057DCF0<0xA0> tFourth;         // 0x1B0
    SharedRef_14057DCF0 tRef;               // 0x268
    SharedPtr_14057DCF0 tPtr;               // 0x278

    ~Owner_14057DCF0();
};

// Destroys the members in reverse order: the two shared references, then the four strings.
// 0x000000014057DCF0
Owner_14057DCF0::~Owner_14057DCF0()
{
}
