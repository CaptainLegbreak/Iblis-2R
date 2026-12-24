struct Allocator_140CB5290
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416B0B20[];   // 0x00000001416B0B20
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct Object_1405F75A0;
Object_1405F75A0* sub_00000001405F75A0(Object_1405F75A0* pThis, const char* szName, void* pOwner);   // 0x00000001405F75A0

// A text with room for some characters in place; the top bit of its capacity says the storage is its own.
template <int N> struct Text_140CB5290
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[N + 1];                    // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x8000000000000000ull | N;
        pData[0] = 0;
    }
    void Clear()
    {
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: a loop that leaves no code; it keeps the store of pData below where the original has it
        nSize = 0;
        pData = aInline;
        pData[0] = 0;
        nCapacity = 0x8000000000000000ull | N;
    }
};

// A flag, set from the start, and the text it goes with.
template <int N> struct Flagged_140CB5290
{
    bool b;                                 // 0x00
    Text_140CB5290<N> t;                    // 0x08

    void Init()
    {
        b = true;
        t.Init();
    }
};

#pragma pack(push, 4)
struct Object_140CB5290
{
    const void* pVtbl;                      // 0x000
    char unk008[0x88 - 0x8];
    void* p088;                             // 0x088
    int n090;                               // 0x090
    char a094[13];                          // 0x094
    char unk0A1[0xA8 - 0xA1];
    void* p0A8;                             // 0x0A8
    void* p0B0;                             // 0x0B0
    void* p0B8;                             // 0x0B8
    bool b0C0;                              // 0x0C0
    char unk0C1[0xC8 - 0xC1];
    char a0C8[2];                           // 0x0C8
    char unk0CA[0xCC - 0xCA];
    char a0CC[0x3C];                        // 0x0CC
    Flagged_140CB5290<15> t108;             // 0x108
    Text_140CB5290<15> t138;                // 0x138
    bool b160;                              // 0x160
    bool b161;                              // 0x161
    char unk162[0x168 - 0x162];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    Text_140CB5290<0x9A> t180;              // 0x180
    void* p238;                             // 0x238
    void* p240;                             // 0x240
    void* pEntries;                         // 0x248
    unsigned long long nEntries;            // 0x250
    unsigned long long nEntriesMax;         // 0x258
    char aEntries[0x2D0 - 0x260];           // 0x260
};
#pragma pack(pop)

inline Object_140CB5290* Construct_140CB5290(Object_140CB5290* pThis, const char* szName, void* pOwner)
{
    sub_00000001405F75A0((Object_1405F75A0*)pThis, szName, pOwner);
    pThis->pVtbl = g_00000001416B0B20;
    pThis->p088 = 0;
    pThis->n090 = 0;
    memset(pThis->a094, 0, sizeof(pThis->a094));
    memset(pThis->a0C8, 0, sizeof(pThis->a0C8));
    pThis->p0A8 = 0;
    pThis->p0B0 = 0;
    pThis->p0B8 = 0;
    pThis->b0C0 = true;
    memset(pThis->a0CC, 0, sizeof(pThis->a0CC));
    pThis->t108.Init();
    pThis->t138.Init();
    pThis->b160 = false;
    pThis->b161 = false;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->t180.Clear();
    pThis->p238 = 0;
    pThis->p240 = 0;
    pThis->nEntries = 0;
    pThis->pEntries = pThis->aEntries;
    pThis->nEntriesMax = 0x8000000000000009ull;
    return pThis;
}

// Allocates the 0x2D0-byte widget, runs the base constructor with the two arguments, then sets the derived class's
// table and members. Null when the allocation fails.
// 0x0000000140CB5290
Object_140CB5290* sub_0000000140CB5290(void* pUnused, const char* szName, void* pOwner)
{
    void* pMemory = reinterpret_cast<Allocator_140CB5290*>((char*)&g_0000000141998D18)->Alloc(0x2D0, 4);
    return pMemory ? Construct_140CB5290((Object_140CB5290*)pMemory, szName, pOwner) : 0;
}
