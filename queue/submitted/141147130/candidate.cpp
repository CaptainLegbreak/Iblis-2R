// Destructor: drops a shared reference, frees the text, then drops the other reference (members destroyed in reverse order).
#include <atomic>
#include <intrin.h>
#include <intrin.h>

class RefCount_0000000141147130
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_0000000141147130
{
    void* pObject;
    RefCount_0000000141147130* pRef;

    __forceinline ~SharedPtr_0000000141147130()
    {
        RefCount_0000000141147130* p = pRef;
        if (p && ((*(std::atomic<int>*)(&p->nUses)).fetch_sub(1) - 1) == 0)
        {
            p->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_141147130
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10: negative while the text is in the buffer
    char aBuffer[0x10];                     // 0x18

    __forceinline ~String_141147130()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_0000000141147130
{
    SharedPtr_0000000141147130 tFirst;      // 0x00
    String_141147130 tText;                 // 0x10
    SharedPtr_0000000141147130 tSecond;     // 0x38

    __forceinline ~Object_0000000141147130() {}
};

// 0x0000000141147130
void sub_0000000141147130(Object_0000000141147130* pThis)
{
    pThis->~Object_0000000141147130();
}
