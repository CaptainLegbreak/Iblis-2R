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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
extern "C" unsigned long long strlen(const char*);
extern "C" void* memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(strlen, memcpy)

// Copies the string into a block from the default allocator.
// 0x0000000140BD1F90
char* sub_0000000140BD1F90(const char* szString)
{
    long long nLength = -1; do { ++nLength; } while ((szString + 1)[nLength - 1]); unsigned long long nSize = nLength + 1;
    char* szCopy = (char*)GetAllocator()->Allocate(nSize ? nSize : 1, 16);
    memcpy(szCopy, szString, nSize);
    return szCopy;
}
