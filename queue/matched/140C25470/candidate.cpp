#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator_140B3AC60 : IAllocator_415AEB00
{
    void Slot0() override;   // 0x00000001405DB460
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) override;   // 0x0000000140B3AB00
    void Slot2() override;   // 0x0000000140B3AB40
    void Slot3() override;   // 0x0000000140B3ABB0
    void Free(void* pMemory) override;   // 0x0000000140B3ABF0
    virtual void Slot5();   // 0x0000000140B3AC30
};
extern DefaultAllocator_140B3AC60 g_0000000141FA3C18;   // 0x0000000141FA3C18

// The recorded body of 0x140B3AC60, which the link built into this function: the process allocator, made on first use.
__forceinline IAllocator_415AEB00* GetAllocator()
{
    static IAllocator_415AEB00* s_pAllocator = new (&g_0000000141FA3C18) DefaultAllocator_140B3AC60();
    return s_pAllocator;
}

typedef void (*Release_140C25470)(void* pData);
static Release_140C25470 g_0000000141E69C80;   // 0x0000000141E69C80
// non-original: gives the pointer a writer, as the original file has
void SetRelease_140C25470(Release_140C25470 pfnRelease) { g_0000000141E69C80 = pfnRelease; }

struct Tile_140C25470
{
    char _pad00[0x18];
    int nHandle;                            // 0x18
};
struct Project_140C25470
{
    char _pad00[0x10];
    int nWidth;                             // 0x10
    int nHeight;                            // 0x14
    unsigned int aOffsets[1];               // 0x18

    Tile_140C25470* GetTile(int nIndex)
    {
        return reinterpret_cast<Tile_140C25470*>(reinterpret_cast<char*>(this) + aOffsets[nIndex]);
    }
};

// Releases every tile of the project, then frees it.
// 0x0000000140C25470
void sub_0000000140C25470(Project_140C25470* pProject)
{
    if (!pProject)
        return;
    unsigned int nCount = pProject->nHeight * pProject->nWidth;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        Tile_140C25470* pTile = pProject->GetTile(i);
        if (pTile)
        {
            if (g_0000000141E69C80)
                g_0000000141E69C80(&pTile->nHandle);
            pTile->nHandle = 0;
        }
    }
    GetAllocator()->Free(pProject);
}
