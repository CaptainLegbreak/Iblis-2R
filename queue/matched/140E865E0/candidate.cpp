typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140E865E0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Entry_140E5F3C0;
struct Array_140E5F3C0
{
    Entry_140E5F3C0* pEntries;   // 0x00
    unsigned int nCount;         // 0x08
};
void sub_0000000140E5F3C0(Array_140E5F3C0* pArray);   // 0x0000000140E5F3C0

// A buffer from the engine heap, freed through the installed hook.
struct Buffer_140E865E0
{
    void* pData;                // 0x00
    unsigned int nCount;        // 0x08

    ~Buffer_140E865E0()
    {
        if (pData)
        {
            Free_140E865E0(pData);
            pData = nullptr;
        }
    }
};

struct Tables_140E865E0
{
    char pad0x00[0x18];
    Buffer_140E865E0 tFirst;                // 0x18
    Buffer_140E865E0 tSecond;               // 0x28
    Buffer_140E865E0 tThird;                // 0x38
    Buffer_140E865E0 tFourth;               // 0x48
    Buffer_140E865E0 tFifth;                // 0x58
    Buffer_140E865E0 tSixth;                // 0x68
    char aSlots[16 * sizeof(Array_140E5F3C0) + 7];   // 0x78 (16 arrays, 8-aligned inside)

    ~Tables_140E865E0();
};

// Releases the sixteen slot arrays held in the aligned storage, then the six buffers.
// 0x0000000140E865E0
Tables_140E865E0::~Tables_140E865E0()
{
    Array_140E5F3C0* pSlots = (Array_140E5F3C0*)(((unsigned long long)aSlots + 7) & ~7ull);
    for (int i = 0; i < 16; ++i)
        sub_0000000140E5F3C0(&pSlots[i]);
}
