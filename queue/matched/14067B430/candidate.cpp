#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Owner_1401C8C90;
void sub_00000001401C8B20(Owner_1401C8C90* pThis);   // 0x00000001401C8B20

struct String_14067B430
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: the text is in aBuffer
    char aBuffer[16];

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Object_14067B430
{
    char aBase[0xAB0];                      // 0x000
    String_14067B430 sFirst;                // 0xAB0
    String_14067B430 sSecond;               // 0xAD8
    char aUnkB00[0x10];
};

// Scalar deleting destructor (compiler-made in the original): frees both strings, runs the base destructor,
// then frees when bit 0 of the flags is set, through the sized delete when bit 2 is set and the heap otherwise.
// 0x000000014067B430
void* sub_000000014067B430(Object_14067B430* pObject, unsigned int nFlags)
{
    pObject->sSecond.Destroy();
    pObject->sFirst.Destroy();
    sub_00000001401C8B20(reinterpret_cast<Owner_1401C8C90*>(pObject));
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0xB10);
    }
    return pObject;
}
