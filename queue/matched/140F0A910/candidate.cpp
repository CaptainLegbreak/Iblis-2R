typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140F0A910(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Entry_140EE3690;
struct Array_140EE3690
{
    Entry_140EE3690* pEntries;   // 0x00
    unsigned int nCount;         // 0x08
};
void sub_0000000140EE3690(Array_140EE3690* pArray);   // 0x0000000140EE3690

// A buffer from the engine heap, freed through the installed hook.
struct Buffer_140F0A910
{
    void* pData;                // 0x00
    unsigned int nCount;        // 0x08

    ~Buffer_140F0A910()
    {
        if (pData)
        {
            Free_140F0A910(pData);
            pData = nullptr;
        }
    }
};

struct Tables_140F0A910
{
    char pad0x00[0x18];
    Buffer_140F0A910 tFirst;                // 0x18
    Buffer_140F0A910 tSecond;               // 0x28
    Buffer_140F0A910 tThird;                // 0x38
    Buffer_140F0A910 tFourth;               // 0x48
    Buffer_140F0A910 tFifth;                // 0x58
    Buffer_140F0A910 tSixth;                // 0x68
    char aSlots[16 * sizeof(Array_140EE3690) + 7];   // 0x78 (16 arrays, 8-aligned inside)

    ~Tables_140F0A910();
};

// Releases the sixteen slot arrays held in the aligned storage, then the six buffers.
// 0x0000000140F0A910
Tables_140F0A910::~Tables_140F0A910()
{
    Array_140EE3690* pSlots = (Array_140EE3690*)(((unsigned long long)aSlots + 7) & ~7ull);
    for (int i = 0; i < 16; ++i)
        sub_0000000140EE3690(&pSlots[i]);
}
