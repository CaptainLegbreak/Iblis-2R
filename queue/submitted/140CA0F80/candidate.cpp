#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator_140BB4BD0 : IAllocator_415AEB00
{
    void Slot0() override;   // 0x000000014064AC10
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) override;   // 0x0000000140BB4A70
    void Slot2() override;   // 0x0000000140BB4AB0
    void Slot3() override;   // 0x0000000140BB4B20
    void Free(void* pMemory) override;   // 0x0000000140BB4B60
    virtual void Slot5();   // 0x0000000140BB4BA0
};
extern DefaultAllocator_140BB4BD0 g_0000000142093230;   // 0x0000000142093230

// The recorded body of 0x140BB4BD0, which the link built into this function: the process allocator, made on first use.
__forceinline IAllocator_415AEB00* GetAllocator()
{
    static IAllocator_415AEB00* s_pAllocator = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
    return s_pAllocator;
}

typedef void (*Release_140CA0F80)(void* pData);
static Release_140CA0F80 g_0000000141F58EF0;   // 0x0000000141F58EF0
// non-original: gives the pointer a writer, as the original file has
void SetRelease_140CA0F80(Release_140CA0F80 pfnRelease) { g_0000000141F58EF0 = pfnRelease; }

struct Tile_140CA0F80
{
    char _pad00[0x18];
    int nHandle;                            // 0x18
};
struct Project_140CA0F80
{
    char _pad00[0x10];
    int nWidth;                             // 0x10
    int nHeight;                            // 0x14
    unsigned int aOffsets[1];               // 0x18

    Tile_140CA0F80* GetTile(int nIndex)
    {
        return reinterpret_cast<Tile_140CA0F80*>(reinterpret_cast<char*>(this) + aOffsets[nIndex]);
    }
};

// Releases every tile of the project, then frees it.
// 0x0000000140CA0F80
void sub_0000000140CA0F80(Project_140CA0F80* pProject)
{
    if (!pProject)
        return;
    unsigned int nCount = pProject->nHeight * pProject->nWidth;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        Tile_140CA0F80* pTile = pProject->GetTile(i);
        if (pTile)
        {
            if (g_0000000141F58EF0)
                g_0000000141F58EF0(&pTile->nHandle);
            pTile->nHandle = 0;
        }
    }
    GetAllocator()->Free(pProject);
}
