struct Adapter_140AB5FD0;

struct Allocator_140ADEEC0
{
    void* pUnused00;                                // 0x00
    void (*pfnRealloc)(void* pUser, void* pOld, void* pNew, unsigned long long nAlign, bool bZero, const char* pTag, int nLine);   // 0x08
    void* pUser;                                    // 0x10
};

Adapter_140AB5FD0* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0

// Hands the block to the current allocator with 16-byte alignment.
// 0x0000000140ADEEC0
void sub_0000000140ADEEC0(void* pOld, void* pNew)
{
    Allocator_140ADEEC0* pAllocator = reinterpret_cast<Allocator_140ADEEC0*>(sub_0000000140AB5FD0());
    pAllocator->pfnRealloc(pAllocator->pUser, pOld, pNew, 0x10, false, "", 0);
}
