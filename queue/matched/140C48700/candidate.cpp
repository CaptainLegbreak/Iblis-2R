class Allocator_140C48700
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct sub_000000014060E900_Obj;
void sub_000000014060E900(sub_000000014060E900_Obj* pThis);   // 0x000000014060E900
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the sized delete takes the block and its size; the definition was generated from a body that forwards them

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140C48700
{
    char unk0x000[0x860];
    void* pData;                            // 0x860
    unsigned long long nSize;
    long long nCapacity;                    // 0x870  negative: storage not owned
};

// Scalar deleting destructor: frees the owned buffer at 0x860, runs the base destructor, then frees the 0x878-byte object when bit 0 of the flags is set (sized delete when bit 2 is also set).
// 0x0000000140C48700
void* sub_0000000140C48700(Object_140C48700* pObject, unsigned int nFlags)
{
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pObject->pData = nullptr;
    }
    sub_000000014060E900((sub_000000014060E900_Obj*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140C48700*>((char*)&g_0000000141998D18)->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x878);
    }
    return pObject;
}
