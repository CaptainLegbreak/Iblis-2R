#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct sub_000000014067E290_Obj;
void sub_000000014067E290(sub_000000014067E290_Obj* pThis);   // 0x000000014067E290

struct String_140D01C00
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

struct Object_140D01C00
{
    char aBase[0x830];                      // 0x000
    String_140D01C00 sFirst;                // 0x830
    String_140D01C00 sSecond;               // 0x858
    char aUnk880[0x10];
};

// Scalar deleting destructor (compiler-made in the original): frees both strings, runs the base destructor,
// then frees when bit 0 of the flags is set, through the sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140D01C00
void* sub_0000000140D01C00(Object_140D01C00* pObject, unsigned int nFlags)
{
    pObject->sSecond.Destroy();
    pObject->sFirst.Destroy();
    sub_000000014067E290((sub_000000014067E290_Obj*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x890);
    }
    return pObject;
}
