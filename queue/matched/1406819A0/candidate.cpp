struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Base_14066E3D0
{
    char unk0x00[0x168];
    // 0x000000014066E3D0
    ~Base_14066E3D0();
};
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

struct Object_1406819A0 : Base_14066E3D0
{
    char unk0x168[0x10];
    char* pData;                            // 0x178
    unsigned long long nSize;               // 0x180
    long long nCapacity;                    // 0x188, negative while the inline buffer is used

    ~Object_1406819A0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

// Deleting destructor: frees the string's heap buffer, runs the base destructor, then frees the object if asked.
// 0x00000001406819A0
Object_1406819A0* sub_00000001406819A0(Object_1406819A0* pThis, unsigned int nFlags)
{
    pThis->~Object_1406819A0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x190);
    }
    return pThis;
}
