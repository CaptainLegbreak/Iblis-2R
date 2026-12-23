class Heap_140D3E580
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
struct Base_140D3E580
{
    char unk0x00[0x1A0];
    // 0x0000000140675420
    ~Base_140D3E580();
};

struct Entry_140D3E580
{
    char a00[0x28];
    // 0x000000014005CBF0
    ~Entry_140D3E580();
};

struct Object_140D3E580 : Base_140D3E580
{
    Entry_140D3E580 aEntries[7];    // 0x1A0
    char unk0x2B8[0x2E0 - 0x2B8];
};

// Scalar deleting destructor (compiler-made in the original): the implicit destructor destroys the seven entries last
// to first and runs the base destructor, then frees when bit 0 of the flags is set, through the sized delete when bit
// 2 is set and the heap otherwise.
// 0x0000000140D3E580
void* sub_0000000140D3E580(Object_140D3E580* pObject, unsigned int nFlags)
{
    pObject->~Object_140D3E580();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140D3E580*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x2E0);
    }
    return pObject;
}
