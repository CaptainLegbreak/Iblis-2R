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

struct Message_141488200
{
    char aData[0xC0];

    ~Message_141488200();   // 0x0000000141488200
};

struct Object_1412B7430
{
    char aData[0x68];

    ~Object_1412B7430();   // 0x00000001412B7430
};

// A string whose capacity is negative while its storage is not owned.
struct String_1412B72D0
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    ~String_1412B72D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct RefCount_1412B72D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

// A shared pointer: the object and its reference counts.
struct Shared_1412B72D0
{
    void* pObject;                          // 0x00
    RefCount_1412B72D0* pRep;               // 0x08

    ~Shared_1412B72D0()
    {
        RefCount_1412B72D0* pRepCopy = pRep;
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

struct Owner_1412B72D0
{
    char pad00[0x10];
    Message_141488200 tMessage;             // 0x10
    String_1412B72D0 tFirst;                // 0xD0
    char padF8[0x120 - 0xF8];
    String_1412B72D0 tSecond;               // 0x120
    char pad148[0x158 - 0x148];
    Object_1412B7430 tCallbacks;            // 0x158
    char pad1C0[0x1E8 - 0x1C0];
    Shared_1412B72D0 tFirstRef;             // 0x1E8
    Shared_1412B72D0 tSecondRef;            // 0x1F8
    Shared_1412B72D0 tThirdRef;             // 0x208
    Shared_1412B72D0 tFourthRef;            // 0x218

    ~Owner_1412B72D0();
};

// 0x00000001412B72D0
Owner_1412B72D0::~Owner_1412B72D0()
// iblis: differs a destructor; a caller's declaration passes extra arguments it does not read
{
}
