typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Source_140790DE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned long long GetSize();
};

struct Reader_140790D50
{
    char aPad00[0x10];
    Source_140790DE0 tStream;               // 0x10
};

bool sub_0000000140790D50(Reader_140790D50* pThis, void* pBuffer, unsigned int nSize);   // 0x0000000140790D50

inline void* AllocateMemory(unsigned long long nSize)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, 0x40, 0);
    return sub_0000000140771E50(nSize, 0x40, 0);
}

inline void FreeMemory(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// Reads the whole source into a new terminated buffer and returns it with its size; null when it is too big or the
// read fails.
// 0x0000000140790DE0
char* sub_0000000140790DE0(Reader_140790D50* pThis, unsigned int* pSize)
{
    unsigned long long nSize = pThis->tStream.GetSize();
    if (nSize >= 0xFFFFFFFF)
        return nullptr;
    unsigned long long nAlloc = (unsigned int)((unsigned int)nSize + 1);
    if (!(unsigned int)nAlloc)
        return nullptr;
    char* pBuffer = (char*)AllocateMemory(nAlloc);
    if (!pBuffer)
        return nullptr;
    if (sub_0000000140790D50(pThis, pBuffer, (unsigned int)nSize))
    {
        pBuffer[(unsigned int)nSize] = 0;
        *pSize = (unsigned int)nSize;
        return pBuffer;
    }
    FreeMemory(pBuffer);
    return nullptr;
}
