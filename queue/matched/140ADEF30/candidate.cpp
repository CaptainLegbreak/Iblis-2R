#include <cstring>

struct Adapter_140AB5FD0
{
    void* p0;
    void* (*pfnAlloc)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nExtra);
    void* pContext;
};

Adapter_140AB5FD0* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0

// Allocates a zeroed array of nCount elements of nSize bytes.
// 0x0000000140ADEF30
void* sub_0000000140ADEF30(unsigned long long nCount, unsigned long long nSize)
{
    Adapter_140AB5FD0* pHooks = sub_0000000140AB5FD0();
    void* pMemory = pHooks->pfnAlloc(pHooks->pContext, nullptr, nCount * nSize, 0x10, false, "", 0);
    memset(pMemory, 0, nCount * nSize);
    return pMemory;
}
