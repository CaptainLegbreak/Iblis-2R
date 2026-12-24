#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct sub_000000014060E900_Obj;
void sub_000000014060E900(sub_000000014060E900_Obj* pThis);   // 0x000000014060E900

struct String_140C7F890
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

struct Object_140C7F890
{
    char aBase[0x830];                      // 0x000
    String_140C7F890 sFirst;                // 0x830
    String_140C7F890 sSecond;               // 0x858
    char aUnk880[0x10];
};

// Scalar deleting destructor (compiler-made in the original): frees both strings, runs the base destructor,
// then frees when bit 0 of the flags is set, through the sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140C7F890
void* sub_0000000140C7F890(Object_140C7F890* pObject, unsigned int nFlags)
{
    pObject->sSecond.Destroy();
    pObject->sFirst.Destroy();
    sub_000000014060E900((sub_000000014060E900_Obj*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x890);
    }
    return pObject;
}
