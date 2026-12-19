struct Registry_140B36D20;
extern char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Allocator_140B58E20
{
    void* pUnused00;                                // 0x00
    void (*pfnRealloc)(void* pUser, void* pOld, void* pNew, unsigned long long nAlign, bool bZero, const char* pTag, int nLine);   // 0x08
    void* pUser;                                    // 0x10
};

Registry_140B36D20* sub_0000000140B2F040();   // 0x0000000140B2F040

// Hands the block to the current allocator with 16-byte alignment.
// 0x0000000140B58E20
void sub_0000000140B58E20(void* pOld, void* pNew)
{
    Allocator_140B58E20* pAllocator = reinterpret_cast<Allocator_140B58E20*>(sub_0000000140B2F040());
    pAllocator->pfnRealloc(pAllocator->pUser, pOld, pNew, 0x10, false, g_00000001415F6C40, 0);
}
