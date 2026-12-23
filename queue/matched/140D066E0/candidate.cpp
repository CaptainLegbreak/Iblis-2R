// Deleting destructor: installs the class vtable, frees the owned buffer (when the capacity at +0x180 is not
// negative), runs the base destructor, then frees the object if asked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014005F410(void*, int);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address

extern void* g_000000014179AEA0[];   // 0x000000014179AEA0

struct sub_0000000140D066E0_Buffer
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Base_14066E3D0
{
    char unk0x00[0x168];
    // 0x000000014066E3D0
    ~Base_14066E3D0();
};

struct Object_0000000140D066E0 : Base_14066E3D0
{
    void* pUnk0x168;                       // 0x168
    sub_0000000140D066E0_Buffer tBuffer;   // 0x170
};

// 0x0000000140D066E0
Object_0000000140D066E0* sub_0000000140D066E0(Object_0000000140D066E0* pThis, unsigned int nFlags)
{
    *(void***)pThis = g_000000014179AEA0;
    pThis->tBuffer.Release();
    pThis->Base_14066E3D0::~Base_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x1b0);
    }
    return pThis;
}
