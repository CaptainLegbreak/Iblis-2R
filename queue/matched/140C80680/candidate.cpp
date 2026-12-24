class Heap_140156FF0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_00000001405FEA90(void* pThis);   // 0x00000001405FEA90
// iblis: differs the base Widget_1405FEA90 destructor, called here as a plain function on the object

// A heap array whose capacity is negative when it does not own its data.
struct Buffer_140C80680
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
};

struct Object_140C80680
{
    char aBase[0x178];                      // 0x000
    Buffer_140C80680 tFirst;                // 0x178
    Buffer_140C80680 tSecond;               // 0x190
    Buffer_140C80680 tThird;                // 0x1A8
    Buffer_140C80680 tFourth;               // 0x1C0
    char _unk0x1D8[8];
};

// Scalar deleting destructor (compiler-made in the original): frees the four buffers, runs the base destructor,
// then frees when bit 0 of the flags is set, through the sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140C80680
void* sub_0000000140C80680(Object_140C80680* pObject, unsigned int nFlags)
{
    pObject->tFourth.Destroy();
    pObject->tThird.Destroy();
    pObject->tSecond.Destroy();
    pObject->tFirst.Destroy();
    sub_00000001405FEA90(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140156FF0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x1E0);
    }
    return pObject;
}
