class Heap_140C370B0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_0000000140605B70(char* pThis);   // 0x0000000140605B70

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140C370B0
{
    char unk0x000[0x1B0];
    void* pBuffer;                          // 0x1B0
    unsigned long long nLength;
    long long nCapacity;                    // 0x1C0, negative: storage not owned
};

// Scalar deleting destructor: frees the owned buffer, destroys the base, then frees the object when bit 0 of the flags is set,
// through the sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140C370B0
void* sub_0000000140C370B0(Object_140C370B0* pObject, unsigned int nFlags)
{
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pBuffer;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    sub_0000000140605B70((char*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140C370B0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x1E8);
    }
    return pObject;
}
