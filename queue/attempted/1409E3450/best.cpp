// Copies a C string (terminator included) into memory from the given allocation callback; null in, null out.
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);   // 0x00000001415714E0

struct Allocator_1409E3450
{
    void* pContext;                         // 0x00
    void* (*pfnAlloc)(Allocator_1409E3450* pAllocator, int nSize);   // 0x08
};

// 0x00000001409E3450
char* sub_00000001409E3450(Allocator_1409E3450* pAllocator, const char* szSource)
{
    if (!szSource)
        return nullptr;
    int nSize = (int)strlen(szSource) + 1;
    char* pCopy = nSize > 0 ? (char*)pAllocator->pfnAlloc(pAllocator, nSize) : nullptr;
    if (nSize > 0 && !pCopy)
        return nullptr;
    if (nSize >= 0)
        memcpy(pCopy, szSource, (unsigned int)nSize);
    return pCopy;
}
