// A scalar deleting destructor: own vtable, the base destructor, then operator delete through the default allocator.
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
void sub_00000001406657F0(void* pObject);   // 0x00000001406657F0
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern char g_0000000141788AB8[];   // 0x0000000141788AB8
extern void* g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern char g_000000014179F550[];   // 0x000000014179F550

// 0x0000000140D4DF30
void* sub_0000000140D4DF30(void** pObject, unsigned int nFlags)
{
    *pObject = g_000000014179F550;
    sub_00000001406657F0(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8 = g_0000000141788AB8;
            pAllocator = (IAllocator*)&g_0000000141F2E6B8;
            g_0000000141F2E780 = pAllocator;
        }
        pAllocator->Free(pObject);
    }
    return pObject;
}
