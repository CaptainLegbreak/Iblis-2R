struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size

class Heap_140CB9550
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_00000001401C89E0(void* pObject);   // 0x00000001401C89E0
void sub_00000001406736F0(void* pObject);   // 0x00000001406736F0
// iblis: differs called here as a plain function on the object; the tree has it as the base destructor

struct Buffer_140CB9550
{
    void* pData;                            // +0x00
    unsigned long long nLength;             // +0x08
    long long nCapacity;                    // +0x10, negative: storage not owned
};

struct Object_140CB9550
{
    char unk0x000[0x558];
    char aMember558[0x698 - 0x558];         // 0x558
    Buffer_140CB9550 tBuffer698;            // 0x698
    char unk0x6B0[0x938 - 0x6B0];
    Buffer_140CB9550 tBuffer938;            // 0x938
};

// Scalar deleting destructor: frees the two owned buffers, destroys the member at 0x558 and the base, then frees
// the object when bit 0 of the flags is set, through the sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140CB9550
void* sub_0000000140CB9550(Object_140CB9550* pObject, unsigned int nFlags)
{
    if (pObject->tBuffer938.nCapacity >= 0)
    {
        void* pMemory = pObject->tBuffer938.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    if (pObject->tBuffer698.nCapacity >= 0)
    {
        void* pMemory = pObject->tBuffer698.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    sub_00000001401C89E0(pObject->aMember558);
    sub_00000001406736F0(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140CB9550*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x970);
    }
    return pObject;
}
