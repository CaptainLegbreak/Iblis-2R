struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141722678[];   // 0x0000000141722678
struct sub_00000001401C8AB0_Obj;
void sub_00000001401C8AB0(sub_00000001401C8AB0_Obj* pThis);   // 0x00000001401C8AB0
struct Object_1401DACA0;
void sub_00000001401DACA0(Object_1401DACA0*);   // 0x00000001401DACA0
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

struct Buffer_1402259A0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative when the storage is not owned

    void Free()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1402259A0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x5D8 - 0x008];
    Buffer_1402259A0 tBuffer;               // 0x5D8
    char unk0x5F0[0x600 - 0x5F0];
    void (*pfnRelease)(void*);              // 0x600
    void* pHeld;                            // 0x608
    char unk0x610[0x620 - 0x610];
    char aMember[1];                        // 0x620
};

// Scalar deleting destructor: destroys the member at 0x620, releases the held pointer through its function, frees the
// buffer, runs the base destructor, then frees the object when bit 0 is set (sized delete when bit 2 is set).
// 0x00000001402259A0
Object_1402259A0* sub_00000001402259A0(Object_1402259A0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141722678;
    sub_00000001401C8AB0((sub_00000001401C8AB0_Obj*)pThis->aMember);
    if (pThis->pHeld)
        pThis->pfnRelease(pThis->pHeld);
    pThis->tBuffer.Free();
    sub_00000001401DACA0((Object_1401DACA0*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator_415AEB00*)((char*)&g_0000000141A87F18))->Free(pThis);
            return pThis;
        }
        sub_000000014005F410(pThis, 0x850);
    }
    return pThis;
}
