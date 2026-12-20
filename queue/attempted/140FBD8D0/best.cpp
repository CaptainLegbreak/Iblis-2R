typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

// Frees through the installed hook, or the default allocator.
inline void Free_140FBD8D0(void* pMemory, int nFlags)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, nFlags);
    else
        sub_00000001407E3030(pMemory, nFlags);
}

struct Entry_140FBD8D0
{
    void* pUnknown00;                       // 0x00
    void* pUnknown08;                       // 0x08
    void* pBuffer;                          // 0x10
};

struct EntryList_140FBD8D0
{
    Entry_140FBD8D0* pEntries;              // 0x00
    unsigned int nCount;                    // 0x08

    void Clear();
};

// Frees every entry's buffer, then the entries.
// 0x0000000140FBD8D0
void EntryList_140FBD8D0::Clear()
{
    if (!pEntries)
        return;
    Entry_140FBD8D0* pEnd = pEntries + nCount;
    for (int i = -(int)nCount; i < 0; ++i)
    {
        if (pEnd[i].pBuffer)
            Free_140FBD8D0(pEnd[i].pBuffer, 2);
        pEnd[i].pBuffer = nullptr;
    }
    if (pEntries)
    {
        Free_140FBD8D0(pEntries, 0);
        pEntries = nullptr;
    }
}
