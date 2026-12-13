// A scalar deleting destructor: own vtable, the member's destructor, the base's vtable, then operator delete through
// the default allocator (inlined).
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern char g_0000000141788AB8[];   // 0x0000000141788AB8
extern void* g_0000000141F2E6B8;   // 0x0000000141F2E6B8

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern char g_00000001417EBCE8[];   // 0x00000001417EBCE8
extern char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x000000014127ACF0
void* sub_000000014127ACF0(void** pObject, unsigned int nFlags)
{
    pObject[0] = g_00000001417EBCE8;
    sub_0000000140A7CCF0(&pObject[1]);
    pObject[0] = g_000000014176C5F0;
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
