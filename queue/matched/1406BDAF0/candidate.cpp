struct Object_1406BDAF0
{
    const void* pVtbl;                      // 0x000
    unsigned char aUnknown008[0x568 - 0x8];
    void* pBuffer;                          // 0x568
};

struct Base_140688160
{
    ~Base_140688160();   // 0x00000001406736F0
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
extern const char g_0000000141745C20[];   // 0x0000000141745C20

// Deleting destructor: frees the buffer, runs the base destructor, then frees the object if asked.
// 0x00000001406BDAF0
Object_1406BDAF0* sub_00000001406BDAF0(Object_1406BDAF0* pThis, unsigned int nFlags)
{
    *(const void* volatile*)&pThis->pVtbl = g_0000000141745C20;   // non-original: volatile keeps the vtable store before the buffer read
    void* pBuffer = *(void* volatile*)&pThis->pBuffer;   // non-original: volatile keeps the read after the vtable store
    if (pBuffer)
        ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pBuffer);
    reinterpret_cast<Base_140688160*>(pThis)->~Base_140688160();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x5A8);
    }
    return pThis;
}
