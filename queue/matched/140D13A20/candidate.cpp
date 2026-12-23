class Heap_140D13A20
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Widget_14066E3D0
{
    ~Widget_14066E3D0();   // 0x000000014066E3D0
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

struct Object_140D13A20
{
    char unk0x000[0x178];
    void* pBuffer;                          // 0x178
    unsigned long long nLength;
    long long nCapacity;                    // 0x188, negative: storage not owned
};

// Scalar deleting destructor: frees the owned buffer, destroys the base, then frees the object when bit 0 of the flags is set,
// through the sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140D13A20
void* sub_0000000140D13A20(Object_140D13A20* pObject, unsigned int nFlags)
{
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pBuffer;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    ((Widget_14066E3D0*)((char*)pObject))->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140D13A20*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x1A0);
    }
    return pObject;
}
