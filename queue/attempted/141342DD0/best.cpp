// Deleting destructor entered through a virtual base: steps back to the full object, runs the member destructor, resets the vtables
// and frees the object with the default allocator when asked.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141732030[];   // 0x0000000141732030
extern const char g_00000001417320E0[];   // 0x00000001417320E0
void sub_0000000141142F20(void* pMember);   // 0x0000000141142F20

// 0x0000000141342DD0
void* sub_0000000141342DD0(char* pBase, unsigned nFlags)
{
    char* pObject = (char*)((unsigned long long)pBase - 0x80);
    sub_0000000141142F20(pObject + 0x10);
    int nOffset = (*(int**)pObject)[1];
    *(const void**)(pObject + nOffset) = g_0000000141732030;
    *(const void**)pBase = g_00000001417320E0;
    if (nFlags & 1)
    {
        if (!g_0000000141F2E780)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
        }
        if (pObject)
            g_0000000141F2E780->Free(pObject);
    }
    return pObject;
}
