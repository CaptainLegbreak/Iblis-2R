// Deleting destructor: installs the class vtable, frees the owned buffer (when the capacity at +0xAA0 is not
// negative), runs the base destructor, then frees the object if asked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

extern void* g_00000001416A84B0[];   // 0x00000001416A84B0

struct sub_0000000140C432D0_Buffer
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_0000000140C432D0
{
    void** pVtbl;                   // 0x000
    char _unk0x008[0xA88];
    sub_0000000140C432D0_Buffer tBuffer;   // 0xA90
};

struct Owner_140186870;
void sub_0000000140186700(Owner_140186870* pThis);   // 0x0000000140186700

// 0x0000000140C432D0
Object_0000000140C432D0* sub_0000000140C432D0(Object_0000000140C432D0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416A84B0;
    pThis->tBuffer.Release();
    sub_0000000140186700(reinterpret_cast<Owner_140186870*>(pThis));
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0xad0);
    }
    return pThis;
}
