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

class RefCount_14097C860
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Shared_14097C860
{
    void* p;                            // 0x00
    RefCount_14097C860* pRefCount;      // 0x08

    ~Shared_14097C860()
    {
        RefCount_14097C860* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct SharedVector_1402A3A60
{
    Shared_14097C860* pData;            // 0x00
    unsigned long long nCount;          // 0x08

    ~SharedVector_1402A3A60();
};
void sub_00000001402A3A60(SharedVector_1402A3A60* pVector);   // 0x00000001402A3A60

inline SharedVector_1402A3A60::~SharedVector_1402A3A60()
{
    for (Shared_14097C860* p = pData, *pEnd = pData + nCount; p != pEnd; ++p)
        p->~Shared_14097C860();
    nCount = 0;
    sub_00000001402A3A60(this);
}

struct String_140035890
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10
    char aBuffer[16];                                // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Entry_14097C860
{
    char _unk0x00[0x10];
    String_140035890 tName;             // 0x10
    char _unk0x38[0x8];
    SharedVector_1402A3A60 tItems;      // 0x40

    ~Entry_14097C860();
};

// 0x000000014097C860
Entry_14097C860::~Entry_14097C860()
{
}
