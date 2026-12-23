class Heap_14018B6C0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_000000014066E3D0(void* pThis);   // 0x000000014066E3D0
// iblis: differs the base Widget_14066E3D0 destructor, called here as a plain function on the object

// A heap array whose capacity is negative when it does not own its data.
struct Buffer_140D02A10
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = nullptr;
        }
    }
};

struct Object_140D02A10
{
    char aBase[0x178];                      // 0x000
    Buffer_140D02A10 tFirst;                // 0x178
    Buffer_140D02A10 tSecond;               // 0x190
    Buffer_140D02A10 tThird;                // 0x1A8
    Buffer_140D02A10 tFourth;               // 0x1C0
    char _unk0x1D8[8];
};

// Scalar deleting destructor (compiler-made in the original): frees the four buffers, runs the base destructor,
// then frees when bit 0 of the flags is set, through the sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140D02A10
void* sub_0000000140D02A10(Object_140D02A10* pObject, unsigned int nFlags)
{
    pObject->tFourth.Destroy();
    pObject->tThird.Destroy();
    pObject->tSecond.Destroy();
    pObject->tFirst.Destroy();
    sub_000000014066E3D0(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_14018B6C0*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x1E0);
    }
    return pObject;
}
