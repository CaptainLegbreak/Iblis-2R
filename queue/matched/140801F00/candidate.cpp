typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Source_140801F00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned long long GetSize();
};

struct Reader_140801E70
{
    char aPad00[0x10];
    Source_140801F00 tStream;               // 0x10
};

bool sub_0000000140801E70(Reader_140801E70* pThis, void* pBuffer, unsigned int nSize);   // 0x0000000140801E70

inline void* AllocateMemory(unsigned long long nSize)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, 0x40, 0);
    return sub_00000001407E2F70(nSize, 0x40, 0);
}

inline void FreeMemory(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// Reads the whole source into a new terminated buffer and returns it with its size; null when it is too big or the
// read fails.
// 0x0000000140801F00
char* sub_0000000140801F00(Reader_140801E70* pThis, unsigned int* pSize)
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
    if (sub_0000000140801E70(pThis, pBuffer, (unsigned int)nSize))
    {
        pBuffer[(unsigned int)nSize] = 0;
        *pSize = (unsigned int)nSize;
        return pBuffer;
    }
    FreeMemory(pBuffer);
    return nullptr;
}
