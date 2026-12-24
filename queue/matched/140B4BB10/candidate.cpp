
#include <cstring>

class IAllocator_140B4BB10
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
};

// 0x0000000140B4BB10
char* sub_0000000140B4BB10(const char* szText, IAllocator_140B4BB10* pAllocator)
{
    unsigned long long nSize = strlen(szText) + 1;
    void* pCopy = pAllocator->Alloc(nSize, 16);
    memcpy(pCopy, szText, nSize);
    return (char*)pCopy;
}
