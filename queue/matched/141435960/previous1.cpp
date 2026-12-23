// Closes a mapped view: unmaps it and closes the mapping handle, then frees the object when it was allocated or
// resets it otherwise.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(const void* lpBaseAddress);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);

void sub_000000014157AA04(void* pBlock);   // 0x000000014157AA04
// iblis: differs the block to free is passed through here; the other declaration ignores the argument
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458

// LTCG inlined sub_0000000140AF0C60 (the block free) here.
inline void sub_0000000140AF0C60(void* pBlock)
{
    if (pBlock == g_00000001416EC0E8)
        return;
    if (g_0000000141F68458)
        g_0000000141F68458(g_0000000141F68450, pBlock);
    else
        sub_000000014157AA04(pBlock);
}

struct MappedView_141435960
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

// 0x0000000141435960
void sub_0000000141435960(MappedView_141435960* pView)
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
        sub_0000000140AF0C60(pView);
    }
    else
    {
        memset(pView, 0, sizeof(*pView));
        pView->nState = -1;
    }
}
