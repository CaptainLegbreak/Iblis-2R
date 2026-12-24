#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Something counted: the original changes the count with lock inc and lock xadd on [p+8].
struct Shared_00000001405A5060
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
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
// The characters of a shared text, after their count and length.
struct Name_14078E9D0 : Shared_00000001405A5060
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_14078E9D0(const Name_14078E9D0* p)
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
__forceinline bool HasText_14078E9D0(const Name_14078E9D0* p)
{
    const char* pText = Data_14078E9D0(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}

struct Ref_14078E9D0
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Ref_14078E9D0() {}
    __forceinline explicit Ref_14078E9D0(Shared_00000001405A5060* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_14078E9D0(const Ref_14078E9D0& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_14078E9D0()
    {
        if (p)
            p->Release();
    }
    void sub_0000000140773F70(const char* szPath, unsigned int nLength);   // 0x0000000140773F70
};
// Adds a text to another.
__forceinline void Append_14078E9D0(Ref_14078E9D0& tTo, const Ref_14078E9D0& tFrom)
{
    const Name_14078E9D0* pName = static_cast<const Name_14078E9D0*>(tFrom.p);
    if (HasText_14078E9D0(pName))
    {
        unsigned int nLength = pName->nLength & 0x3FFFFFFF;
        const char* pText = pName->aText;
        if (pName->nLength < 0)
            pText = *(const char* const*)pText;
        tTo.sub_0000000140773F70(pText, nLength);
    }
}
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
SharedRef_00000001405A5060* sub_0000000140773C90(SharedRef_00000001405A5060* pOut, const char* pFormat, ...);   // 0x0000000140773C90
int sub_000000014078D0A0(void* thread);   // 0x000000014078D0A0

// A thread the program knows about.
struct ThreadSlot_140E59EF0
{
    unsigned int nThreadId;                 // 0x00
    unsigned int nPad;                      // 0x04
    void* pThread;                          // 0x08
    unsigned long long n10;                 // 0x10
};
extern ThreadSlot_140E59EF0* g_0000000141D3AFD0;   // 0x0000000141D3AFD0
extern int g_0000000141C48F60;   // 0x0000000141C48F60

__forceinline void* Thread_14078E9D0(unsigned int n) { return g_0000000141D3AFD0[n].pThread; }
// The processors a thread may use, a few of them in place.
struct Mask_14078E9D0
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
struct Worker_14078E9D0
{
    unsigned char pad00[0x10];
    unsigned int nThread;                   // 0x10
    int nPriority;                          // 0x14
    unsigned char pad18[8];
    Mask_14078E9D0 tMask;                   // 0x20
};
struct Pool_14078E9D0
{
    unsigned char pad00[0x18];
    Worker_14078E9D0** ppWorkers;           // 0x18
    unsigned int nWorkers;                  // 0x20
};

// Adds a line on each worker of a pool: the processors it may use, and its priority as a letter.
// 0x000000014078E9D0
void sub_000000014078E9D0(const Pool_14078E9D0* pPool, Ref_14078E9D0* pText)
{
    const unsigned int nWorkers = pPool->nWorkers;
    for (unsigned int i = 0; i < nWorkers; ++i)
    {
        const Worker_14078E9D0* pWorker = pPool->ppWorkers[i];
        if (!pWorker)
            continue;
        int nPriority = pWorker->nPriority;
        if (pWorker->nThread != (unsigned int)g_0000000141C48F60)
            {
            const ThreadSlot_140E59EF0* pSlots = g_0000000141D3AFD0;
            nPriority = sub_000000014078D0A0(pSlots[pWorker->nThread].pThread);
        }
        {
            Ref_14078E9D0 tMask;
            Append_14078E9D0(*pText, *reinterpret_cast<const Ref_14078E9D0*>(sub_0000000140773C90(reinterpret_cast<SharedRef_00000001405A5060*>(&tMask), "[%llX", pWorker->tMask.Low64())));
        }
        switch (nPriority)
        {
        case 0: pText->sub_0000000140773F70(" b] ", 4); break;
        case 1: pText->sub_0000000140773F70(" B] ", 4); break;
        case 2: pText->sub_0000000140773F70(" N] ", 4); break;
        case 3: pText->sub_0000000140773F70(" H] ", 4); break;
        case 4: pText->sub_0000000140773F70(" C] ", 4); break;
        }
    }
}
