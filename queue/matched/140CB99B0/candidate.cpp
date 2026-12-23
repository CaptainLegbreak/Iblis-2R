class Heap_140CB99B0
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
struct Base_14066E3D0
{
    char unk0x00[0x168];
    // 0x000000014066E3D0
    ~Base_14066E3D0();
};

struct Entry_140CB9AC0
{
    char a00[0x510];
    // 0x0000000140CB9AC0
    ~Entry_140CB9AC0();
};

struct Object_140CB99B0 : Base_14066E3D0
{
    Entry_140CB9AC0 aEntries[4];    // 0x168
    char unk0x15A8[0x15E8 - 0x15A8];
};

// Scalar deleting destructor (compiler-made in the original): the implicit destructor destroys the four entries last
// to first and runs the base destructor, then frees when bit 0 of the flags is set, through the sized delete when bit
// 2 is set and the heap otherwise.
// 0x0000000140CB99B0
void* sub_0000000140CB99B0(Object_140CB99B0* pObject, unsigned int nFlags)
{
    pObject->~Object_140CB99B0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140CB99B0*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x15E8);
    }
    return pObject;
}
