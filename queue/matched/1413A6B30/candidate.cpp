// Closes a mapped view: unmaps it and closes the mapping handle, then frees the object when it was allocated or
// resets it otherwise.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(const void* lpBaseAddress);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);

void sub_00000001414E8158(void* pBlock);   // 0x00000001414E8158
// iblis: differs the block to free is passed through here; the other declaration ignores the argument
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8

// LTCG inlined sub_0000000140A76ED0 (the block free) here.
inline void sub_0000000140A76ED0(void* pBlock)
{
    if (pBlock == "")
        return;
    if (g_0000000141E791E8)
        g_0000000141E791E8(g_0000000141E791E0, pBlock);
    else
        sub_00000001414E8158(pBlock);
}

struct MappedView_1413A6B30
{
    void* p0;                   // 0x00
    void* pView;                // 0x08
    void* p10;                  // 0x10
    bool bAllocated;            // 0x18
    char pad19[7];              // 0x19
    void* p20;                  // 0x20
    void* hMapping;             // 0x28
    int nState;                 // 0x30
    int n34;                    // 0x34
};

// 0x00000001413A6B30
void sub_00000001413A6B30(MappedView_1413A6B30* pView)
{
    if (!pView)
        return;
    if (pView->hMapping)
    {
        UnmapViewOfFile(pView->pView);
        CloseHandle(pView->hMapping);
        pView->pView = 0;
        pView->hMapping = 0;
    }
    if (pView->bAllocated)
    {
        sub_0000000140A76ED0(pView);
    }
    else
    {
        memset(pView, 0, sizeof(*pView));
        pView->nState = -1;
    }
}
