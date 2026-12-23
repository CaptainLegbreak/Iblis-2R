#include <atomic>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Something counted: the original changes the count with lock inc and lock xadd on [p+8].
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;                 // 0x08
    int n0C;                                // 0x0C

    __forceinline void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
// The characters of a shared text, after their count and length.
struct Name_1407FFAF0 : Shared_0000000140614050
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_1407FFAF0(const Name_1407FFAF0* p)
{
    const char* pText = nullptr;
    if (p)
    {
        pText = p->aText;
        if (p->nLength < 0)
            pText = *(const char* const*)pText;
    }
    return pText;
}
// Tells whether a shared text has any characters.
__forceinline bool HasText_1407FFAF0(const Name_1407FFAF0* p)
{
    const char* pText = Data_1407FFAF0(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}

struct Ref_1407FFAF0
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Ref_1407FFAF0() {}
    __forceinline explicit Ref_1407FFAF0(Shared_0000000140614050* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_1407FFAF0(const Ref_1407FFAF0& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_1407FFAF0()
    {
        if (p)
            p->Release();
    }
    void sub_00000001407E5090(const char* szPath, unsigned int nLength);   // 0x00000001407E5090
};
// Adds a text to another.
__forceinline void Append_1407FFAF0(Ref_1407FFAF0& tTo, const Ref_1407FFAF0& tFrom)
{
    const Name_1407FFAF0* pName = static_cast<const Name_1407FFAF0*>(tFrom.p);
    if (HasText_1407FFAF0(pName))
    {
        unsigned int nLength = pName->nLength & 0x3FFFFFFF;
        const char* pText = pName->aText;
        if (pName->nLength < 0)
            pText = *(const char* const*)pText;
        tTo.sub_00000001407E5090(pText, nLength);
    }
}
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
SharedRef_0000000140614050* sub_00000001407E4DB0(SharedRef_0000000140614050* pOut, const char* pFormat, ...);   // 0x00000001407E4DB0
int sub_00000001407FE1C0(void* thread);   // 0x00000001407FE1C0

// A thread the program knows about.
struct ThreadSlot_140EDE1C0
{
    unsigned int nThreadId;                 // 0x00
    unsigned int nPad;                      // 0x04
    void* pThread;                          // 0x08
    unsigned long long n10;                 // 0x10
};
extern ThreadSlot_140EDE1C0* g_0000000141E2A280;   // 0x0000000141E2A280
extern int g_0000000141D38140;   // 0x0000000141D38140

__forceinline void* Thread_1407FFAF0(unsigned int n) { return g_0000000141E2A280[n].pThread; }
// The processors a thread may use, a few of them in place.
struct Mask_1407FFAF0
{
    unsigned int nCount;                    // 0x00: the top bit says that the words are elsewhere
    unsigned int nPad;                      // 0x04
    union
    {
        unsigned int aNear[4];              // 0x08
        const unsigned int* pFar;
    };

    __forceinline unsigned int Count() const { return nCount & 0x7FFFFFFF; }
    __forceinline const unsigned int* Words() const
    {
        return (int)nCount < 0 ? pFar : (const unsigned int*)(((unsigned long long)&aNear[0] + 3) & ~3ull);
    }
    __forceinline unsigned int Word(unsigned int n) const { return n >= Count() ? 0 : Words()[n]; }
    __forceinline unsigned long long Low64() const { return Word(0) | (unsigned long long)Word(1) << 32; }
};
struct Worker_1407FFAF0
{
    unsigned char pad00[0x10];
    unsigned int nThread;                   // 0x10
    int nPriority;                          // 0x14
    unsigned char pad18[8];
    Mask_1407FFAF0 tMask;                   // 0x20
};
struct Pool_1407FFAF0
{
    unsigned char pad00[0x18];
    Worker_1407FFAF0** ppWorkers;           // 0x18
    unsigned int nWorkers;                  // 0x20
};

// Adds a line on each worker of a pool: the processors it may use, and its priority as a letter.
// 0x00000001407FFAF0
void sub_00000001407FFAF0(const Pool_1407FFAF0* pPool, Ref_1407FFAF0* pText)
{
    const unsigned int nWorkers = pPool->nWorkers;
    for (unsigned int i = 0; i < nWorkers; ++i)
    {
        const Worker_1407FFAF0* pWorker = pPool->ppWorkers[i];
        if (!pWorker)
            continue;
        int nPriority = pWorker->nPriority;
        if (pWorker->nThread != (unsigned int)g_0000000141D38140)
            {
            const ThreadSlot_140EDE1C0* pSlots = g_0000000141E2A280;
            nPriority = sub_00000001407FE1C0(pSlots[pWorker->nThread].pThread);
        }
        {
            Ref_1407FFAF0 tMask;
            Append_1407FFAF0(*pText, *reinterpret_cast<const Ref_1407FFAF0*>(sub_00000001407E4DB0(reinterpret_cast<SharedRef_0000000140614050*>(&tMask), "[%llX", pWorker->tMask.Low64())));
        }
        switch (nPriority)
        {
        case 0: pText->sub_00000001407E5090(" b] ", 4); break;
        case 1: pText->sub_00000001407E5090(" B] ", 4); break;
        case 2: pText->sub_00000001407E5090(" N] ", 4); break;
        case 3: pText->sub_00000001407E5090(" H] ", 4); break;
        case 4: pText->sub_00000001407E5090(" C] ", 4); break;
        }
    }
}
