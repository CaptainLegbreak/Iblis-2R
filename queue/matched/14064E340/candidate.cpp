struct Object_14064E340
{
    const void* pVtbl;                      // 0x000
    unsigned char aUnknown008[0x568 - 0x8];
    void* pBuffer;                          // 0x568
};

struct Base_140618770
{
    ~Base_140618770();   // 0x0000000140603E40
};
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
extern const char g_0000000141659048[];   // 0x0000000141659048

// Deleting destructor: frees the buffer, runs the base destructor, then frees the object if asked.
// 0x000000014064E340
Object_14064E340* sub_000000014064E340(Object_14064E340* pThis, unsigned int nFlags)
{
    *(const void* volatile*)&pThis->pVtbl = g_0000000141659048;   // non-original: volatile keeps the vtable store before the buffer read
    void* pBuffer = *(void* volatile*)&pThis->pBuffer;   // non-original: volatile keeps the read after the vtable store
    if (pBuffer)
        (&g_0000000141998D18)->Free(pBuffer);
    reinterpret_cast<Base_140618770*>(pThis)->~Base_140618770();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x5A8);
    }
    return pThis;
}
