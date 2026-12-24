class Heap_1406ABFE0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_0000000140675420(char* pThis);   // 0x0000000140675420
struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30
void sub_000000014065AE60(void* pMember);   // 0x000000014065AE60

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string whose capacity's sign marks storage it does not own.
struct Text_1406ABFE0
{
    void* pBuffer;                          // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10

    ~Text_1406ABFE0()
    {
        if ((unsigned int)nCapacity >= 0)
        {
            void* pMemory = pBuffer;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1406ABFE0
{
    char unk0x000[0x1A8];
    char aArray1A8[0x18];                   // 0x1A8, released by 0x14005CC30
    char aMember1C0[0x18];                  // 0x1C0, released by 0x14065AE60
    Text_1406ABFE0 tText1D8;                // 0x1D8
    char unk0x1F0[0x10];
    Text_1406ABFE0 tText200;                // 0x200
    char unk0x218[0x10];
};

// Scalar deleting destructor: frees the two texts, releases the members at 0x1C0 and 0x1A8, destroys the base, then
// frees the object when bit 0 of the flags is set, through the sized delete when bit 2 is set and the heap otherwise.
// 0x00000001406ABFE0
void* sub_00000001406ABFE0(Object_1406ABFE0* pObject, unsigned int nFlags)
{
    pObject->tText200.~Text_1406ABFE0();
    pObject->tText1D8.~Text_1406ABFE0();
    sub_000000014065AE60(pObject->aMember1C0);
    sub_000000014005CC30((Array_14005CC30*)pObject->aArray1A8);
    sub_0000000140675420((char*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1406ABFE0*)g_0000000141A87F18)->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x228);
    }
    return pObject;
}
