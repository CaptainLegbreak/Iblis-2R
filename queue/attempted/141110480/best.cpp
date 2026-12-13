// A scalar deleting destructor: the member's destructor, then operator delete through the default allocator (inlined).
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

void sub_00000001411083F0(void* pMember);   // 0x00000001411083F0

// 0x0000000141110480
void* sub_0000000141110480(void** pObject, unsigned int nFlags)
{
    sub_00000001411083F0(&pObject[1]);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8 = g_0000000141788AB8;
            pAllocator = (IAllocator*)&g_0000000141F2E6B8;
            g_0000000141F2E780 = pAllocator;
        }
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
