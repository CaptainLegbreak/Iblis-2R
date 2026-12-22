struct Allocator_140CB05F0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_0000000141794100[];   // 0x0000000141794100
void* sub_000000014066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140CB05F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

// A string with a 0x200-byte inline buffer, constructed empty and then cleared.
struct BigString_140CB05F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x200];                    // 0x18

    void Init()
    {
        pData = aInline;
        nSize = 0;
        *pData = 0;
        nCapacity = 0x80000000000001FFull;
        sub_000000014005CEC0((String_14005CEC0*)this, 0);
        pData[0] = 0;
        nSize = 0;
    }
};

struct Object_140CB05F0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    bool aFlags[7];                         // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    void* p180;                             // 0x180
    void* p188;                             // 0x188
    void* p190;                             // 0x190
    String_140CB05F0 t198;                  // 0x198
    String_140CB05F0 t1C0;                  // 0x1C0
    String_140CB05F0 t1E8;                  // 0x1E8
    BigString_140CB05F0 t210;               // 0x210
    int n428;                               // 0x428
    int n42C;                               // 0x42C
    int n430;                               // 0x430
    int n434;                               // 0x434
    void* p438;                             // 0x438
    char unk0x440[0x468 - 0x440];
    bool b468;                              // 0x468
    void* p470;                             // 0x470
};

inline Object_140CB05F0* Construct_140CB05F0(Object_140CB05F0* pThis, void* pFirst, void* pSecond)
{
    sub_000000014066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141794100;
    for (int i = 0; i < 7; ++i)
        pThis->aFlags[i] = true;
    pThis->pVtbl = g_0000000141794100;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->t198.Init();
    pThis->t1C0.Init();
    pThis->t1E8.Init();
    pThis->t210.Init();
    pThis->n428 = 0;
    pThis->n430 = 0;
    pThis->p438 = 0;
    pThis->b468 = false;
    pThis->p470 = 0;
    return pThis;
}

// 0x0000000140CB05F0
Object_140CB05F0* sub_0000000140CB05F0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CB05F0*>(g_0000000141A87F18)->Alloc(0x478, 4);
    if (!pMemory)
        return 0;
    return Construct_140CB05F0((Object_140CB05F0*)pMemory, pFirst, pSecond);
}
