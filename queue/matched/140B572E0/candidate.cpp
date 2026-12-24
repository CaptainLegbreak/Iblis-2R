struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];     // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator;      // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern "C" unsigned long long strlen(const char*);
extern "C" void* memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(strlen, memcpy)

// Copies the string into a block from the default allocator.
// 0x0000000140B572E0
char* sub_0000000140B572E0(const char* szString)
{ const char* k_szString = szString;
    long long& nLength = *(long long*)&szString; nLength = -1;
    do
    {
        ++nLength;
    } while ((k_szString + 1)[nLength - 1]);
    unsigned long long nSize = nLength + 1;
    char* szCopy = (char*)GetAllocator()->Allocate(nSize ? nSize : 1, 16);
    memcpy(szCopy, k_szString, nSize);
    return szCopy;
}
