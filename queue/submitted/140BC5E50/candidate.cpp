extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

class IAllocator_140BC5E50
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
};

// 0x0000000140BC5E50
char* sub_0000000140BC5E50(const char* szText, IAllocator_140BC5E50* pAllocator)
{
    unsigned long long nSize = strlen(szText) + 1;
    void* pCopy = pAllocator->Alloc(nSize, 16);
    memcpy(pCopy, szText, nSize);
    return (char*)pCopy;
}
