// Deleting destructor: frees the owned buffer, runs the base destructor, then frees the object if asked.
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

struct Object_00000001404E5570
{
    char _unk0x000[0x1D8];
    void* pData;                    // 0x1D8
    unsigned long long nCount;      // 0x1E0
    long long nCapacity;            // 0x1E8, negative: storage not owned
};

struct Widget_14066E3D0
{
    ~Widget_14066E3D0();   // 0x000000014066E3D0
};

// 0x00000001404E5570
Object_00000001404E5570* sub_00000001404E5570(Object_00000001404E5570* pThis, unsigned int nFlags)
{
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    ((Widget_14066E3D0*)(reinterpret_cast<char*>(pThis)))->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x208);
    }
    return pThis;
}
