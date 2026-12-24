class Heap_14063C820
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_0000000140605B70(char* pThis);   // 0x0000000140605B70
struct Array_14005CC40;
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40
void sub_00000001405EB510(void* pMember);   // 0x00000001405EB510

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string whose capacity's sign marks storage it does not own.
struct Text_14063C820
{
    void* pBuffer;                          // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10

    ~Text_14063C820()
    {
        if ((unsigned int)nCapacity >= 0)
        {
            void* pMemory = pBuffer;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_14063C820
{
    char unk0x000[0x1A8];
    char aArray1A8[0x18];                   // 0x1A8, released by 0x14005CC40
    char aMember1C0[0x18];                  // 0x1C0, released by 0x1405EB510
    Text_14063C820 tText1D8;                // 0x1D8
    char unk0x1F0[0x10];
    Text_14063C820 tText200;                // 0x200
    char unk0x218[0x10];
};

// Scalar deleting destructor: frees the two texts, releases the members at 0x1C0 and 0x1A8, destroys the base, then
// frees the object when bit 0 of the flags is set, through the sized delete when bit 2 is set and the heap otherwise.
// 0x000000014063C820
void* sub_000000014063C820(Object_14063C820* pObject, unsigned int nFlags)
{
    pObject->tText200.~Text_14063C820();
    pObject->tText1D8.~Text_14063C820();
    sub_00000001405EB510(pObject->aMember1C0);
    sub_000000014005CC40((Array_14005CC40*)pObject->aArray1A8);
    sub_0000000140605B70((char*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_14063C820*)g_0000000141998D18)->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x228);
    }
    return pObject;
}
