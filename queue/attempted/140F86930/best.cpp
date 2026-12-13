// Constructs a reader object in caller-provided memory.
inline void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }

struct ReaderBase_140F86930
{
    ReaderBase_140F86930();   // 0x0000000140F86600

    void* pVtable;
    struct Range { int nBegin; int nEnd; } tRange;
    int n10;
    short n14;
    short n16;
    int n18;
    char aPad1C[0x1C];
    void* p38;
    void* p40;
    void* p48;
};

extern const void* const g_00000001417B5B10[];   // 0x00000001417B5B10

struct Reader_140F86930 : ReaderBase_140F86930
{
    Reader_140F86930()
    {
        tRange.nBegin = 0;
        tRange.nEnd = 0;
        n18 = 0;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        n10 = 0;
        n14 = 0;
        pVtable = (void*)g_00000001417B5B10;
    }
};

// 0x0000000140F86930
Reader_140F86930* sub_0000000140F86930(void* pMemory)
{
    return new (pMemory) Reader_140F86930;
}
