#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Owner_140186870;
void sub_0000000140186700(Owner_140186870* pThis);   // 0x0000000140186700

struct String_14060BA90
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
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Object_14060BA90
{
    char aBase[0xAB0];                      // 0x000
    String_14060BA90 sFirst;                // 0xAB0
    String_14060BA90 sSecond;               // 0xAD8
    char aUnkB00[0x10];
};

// Scalar deleting destructor (compiler-made in the original): frees both strings, runs the base destructor,
// then frees when bit 0 of the flags is set, through the sized delete when bit 2 is set and the heap otherwise.
// 0x000000014060BA90
void* sub_000000014060BA90(Object_14060BA90* pObject, unsigned int nFlags)
{
    pObject->sSecond.Destroy();
    pObject->sFirst.Destroy();
    sub_0000000140186700(reinterpret_cast<Owner_140186870*>(pObject));
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0xB10);
    }
    return pObject;
}
