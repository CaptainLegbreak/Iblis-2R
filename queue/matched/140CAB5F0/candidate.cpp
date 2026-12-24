struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size

class Heap_140CAB5F0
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner;
void sub_0000000140CB05D0(Owner* pOwner);   // 0x0000000140CB05D0
void sub_0000000140BF6800(void* pMember);   // 0x0000000140BF6800
// iblis: differs the member's array type is not recovered in this unit
void sub_00000001405FEA90(char* pThis);   // 0x00000001405FEA90
// iblis: differs called here as a plain function on the object; the tree has it as the base destructor

struct Buffer_140CAB5F0
{
    void* pData;                            // +0x00
    unsigned long long nLength;             // +0x08
    long long nCapacity;                    // +0x10, negative: storage not owned
};

struct Object_140CAB5F0
{
    char unk0x000[0x180];
    Buffer_140CAB5F0 tBuffer180;            // 0x180
    char unk0x198[0x1C8 - 0x198];
    char aMember1C8[0x18];                  // 0x1C8
    char aMember1E0[0x390 - 0x1E0];         // 0x1E0
    char aTable390[0x10];                   // 0x390
};

// Scalar deleting destructor: clears the table at 0x390 and the arrays at 0x1E0 and 0x1C8, frees the owned buffer,
// destroys the base, then frees the object when bit 0 of the flags is set, through the sized delete when bit 2 is
// set and the heap otherwise.
// 0x0000000140CAB5F0
void* sub_0000000140CAB5F0(Object_140CAB5F0* pObject, unsigned int nFlags)
{
    sub_0000000140CB05D0((Owner*)pObject->aTable390);
    sub_0000000140BF6800(pObject->aMember1E0);
    sub_0000000140BF6800(pObject->aMember1C8);
    if (pObject->tBuffer180.nCapacity >= 0)
    {
        void* pMemory = pObject->tBuffer180.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pObject->tBuffer180.pData = nullptr;
    }
    sub_00000001405FEA90((char*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140CAB5F0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x3E8);
    }
    return pObject;
}
