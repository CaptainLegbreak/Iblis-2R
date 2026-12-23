class Allocator_140CC37F0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct sub_000000014067E290_Obj;
void sub_000000014067E290(sub_000000014067E290_Obj* pThis);   // 0x000000014067E290
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the sized delete takes the block and its size; the definition was generated from a body that forwards them

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_140CC37F0
{
    char unk0x000[0x860];
    void* pData;                            // 0x860
    unsigned long long nSize;
    long long nCapacity;                    // 0x870  negative: storage not owned
};

// Scalar deleting destructor: frees the owned buffer at 0x860, runs the base destructor, then frees the 0x878-byte object when bit 0 of the flags is set (sized delete when bit 2 is also set).
// 0x0000000140CC37F0
void* sub_0000000140CC37F0(Object_140CC37F0* pObject, unsigned int nFlags)
{
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pObject->pData = nullptr;
    }
    sub_000000014067E290((sub_000000014067E290_Obj*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140CC37F0*>((char*)&g_0000000141A87F18)->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x878);
    }
    return pObject;
}
