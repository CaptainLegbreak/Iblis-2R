typedef unsigned long long size_t;
extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);
#pragma intrinsic(memset)
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

typedef void (*PFNFree_1415409F0)(void* pBlock);
extern PFNFree_1415409F0 g_0000000141D653F0;   // 0x0000000141D653F0
void sub_000000014157AA04(void* pBlock);   // 0x000000014157AA04
// iblis: differs the release routine receives the block to free in rcx here; the hook it stands in for takes the same pointer.

struct Stream_1415409F0
{
    void* pBuffer;                  // 0x00
    unsigned char pad08[0x08];
    void* hHandle;                  // 0x10
    unsigned char pad18[0x10];
    bool bBorrowed;                 // 0x28
    unsigned char pad29[0x21CF];
};

// Closes the handle unless borrowed, frees the buffer through the allocator hook, then clears the whole state.
// 0x00000001415409F0
void sub_00000001415409F0(Stream_1415409F0* pStream)
{
    if (pStream == nullptr)
        return;
    if (!pStream->bBorrowed)
        CloseHandle(pStream->hHandle);
    if (pStream->pBuffer)
    {
        if (g_0000000141D653F0)
            g_0000000141D653F0(pStream->pBuffer);
        else
            sub_000000014157AA04(pStream->pBuffer);
    }
    memset(pStream, 0, sizeof(Stream_1415409F0));
}
