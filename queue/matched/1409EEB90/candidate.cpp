// Hands the pending handle back to the source's allocator when there is one, then clears the pending record.
struct Allocator_00000001409EEB90
{
    void* pUnk0x00;
    void* pUnk0x08;
    void (*pfnFree)(Allocator_00000001409EEB90* pAllocator, void* pHandle);   // 0x10
};

struct Source_00000001409EEB90
{
    char unk0x00[0x20];
    void* pData;   // 0x20
    char unk0x28[0x08];
    Allocator_00000001409EEB90* pAllocator;   // 0x30
};

struct Owner_00000001409EEB90
{
    char unk0x00[0xA0];
    Source_00000001409EEB90* pSource;   // 0xA0
    char unk0xA8[0x378];
    void* pHandle;   // 0x420
    void* pExtra;   // 0x428
    int nCount;   // 0x430
};

// 0x00000001409EEB90
void sub_00000001409EEB90(Owner_00000001409EEB90* pThis)
{
    Source_00000001409EEB90* pSource = pThis->pSource;
    if (pSource && pSource->pData)
    {
        void* pHandle = pThis->pHandle;
        Allocator_00000001409EEB90* pAllocator = pSource->pAllocator;
        if (pHandle)
        {
            pAllocator->pfnFree(pAllocator, pHandle);
        }
    }
    pThis->pHandle = 0;
    pThis->pExtra = 0;
    pThis->nCount = 0;
}
