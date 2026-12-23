struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size

class Heap_140D2E440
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

struct Owner;
void sub_0000000140D33430(Owner* pOwner);   // 0x0000000140D33430
void sub_0000000140C71C50(void* pMember);   // 0x0000000140C71C50
// iblis: differs the member's array type is not recovered in this unit
void sub_000000014066E3D0(char* pThis);   // 0x000000014066E3D0
// iblis: differs called here as a plain function on the object; the tree has it as the base destructor

struct Buffer_140D2E440
{
    void* pData;                            // +0x00
    unsigned long long nLength;             // +0x08
    long long nCapacity;                    // +0x10, negative: storage not owned
};

struct Object_140D2E440
{
    char unk0x000[0x180];
    Buffer_140D2E440 tBuffer180;            // 0x180
    char unk0x198[0x1C8 - 0x198];
    char aMember1C8[0x18];                  // 0x1C8
    char aMember1E0[0x390 - 0x1E0];         // 0x1E0
    char aTable390[0x10];                   // 0x390
};

// Scalar deleting destructor: clears the table at 0x390 and the arrays at 0x1E0 and 0x1C8, frees the owned buffer,
// destroys the base, then frees the object when bit 0 of the flags is set, through the sized delete when bit 2 is
// set and the heap otherwise.
// 0x0000000140D2E440
void* sub_0000000140D2E440(Object_140D2E440* pObject, unsigned int nFlags)
{
    sub_0000000140D33430((Owner*)pObject->aTable390);
    sub_0000000140C71C50(pObject->aMember1E0);
    sub_0000000140C71C50(pObject->aMember1C8);
    if (pObject->tBuffer180.nCapacity >= 0)
    {
        void* pMemory = pObject->tBuffer180.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pObject->tBuffer180.pData = nullptr;
    }
    sub_000000014066E3D0((char*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140D2E440*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x3E8);
    }
    return pObject;
}
