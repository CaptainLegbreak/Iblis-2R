// 0x0000000140C3B040: unwinds the stack of open entries from the top: each entry's handlers get a chance to keep it
// (a non-zero state other than 4 stops the unwind); a popped entry also leaves the second list unless a later
// entry there still lists it as a child.
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy)

void* sub_0000000140C3A5C0(unsigned long long nKey);   // 0x0000000140C3A5C0

extern void* g_0000000141D1ED60;   // 0x0000000141D1ED60
extern unsigned long long g_0000000141D1ED68;   // 0x0000000141D1ED68
extern void* g_0000000141D1EFA0;   // 0x0000000141D1EFA0
extern unsigned long long g_0000000141D1EFA8;   // 0x0000000141D1EFA8

struct IHandler_140C3B040
{
    virtual void Slot0();
    virtual int Run(void* pContext);
};
struct IState_140C3B040
{
    virtual void Slot0();
    virtual int GetState();
};

template <class T>
union Tagged_140C3B040
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
    T* Get() { return bHeap ? reinterpret_cast<T*>(nValue & ~1ull) : reinterpret_cast<T*>(this); }
};

struct Entry_140C3B040
{
    char pad00[0x58];
    Tagged_140C3B040<IState_140C3B040> tState;          // 0x58
    char pad60[0x48];
    Tagged_140C3B040<IHandler_140C3B040> tOnTop;        // 0xA8
    char padB0[0x20];
    Tagged_140C3B040<IHandler_140C3B040> tOnPop;        // 0xD0
    char padD8[0x40];
    unsigned long long* pChildren;                      // 0x118
    unsigned long long nChildren;                       // 0x120
    char pad128[0x30];
    int nState;                                         // 0x158
};

static __forceinline unsigned long long* Find(unsigned long long* pFirst, unsigned long long* pLast, unsigned long long nKey)
{
    for (; pFirst != pLast; ++pFirst)
        if (*pFirst == nKey)
            break;
    return pFirst;
}

static __forceinline void Remove(void*& pData, unsigned long long& nCount, unsigned long long nKey)
{
    unsigned long long* pBegin = static_cast<unsigned long long*>(pData);
    unsigned long long* pEnd = pBegin + nCount;
    unsigned long long* pAt = Find(pBegin, pEnd, nKey);
    if (pAt != pEnd)
    {
        memcpy(pAt, pAt + 1, (pEnd - (pAt + 1)) * sizeof(unsigned long long));
        --nCount;
    }
}

// 0x0000000140C3B040
void sub_0000000140C3B040(void* pContext)
{
    unsigned long long* pTop = static_cast<unsigned long long*>(g_0000000141D1ED60) + g_0000000141D1ED68;
    while (pTop != g_0000000141D1ED60)
    {
        unsigned long long nKey = pTop[-1];
        unsigned long long* pSlot = pTop - 1;
        Entry_140C3B040* pEntry = static_cast<Entry_140C3B040*>(sub_0000000140C3A5C0(nKey));
        if (pEntry)
        {
            int nState = 0;
            if (pEntry->tState.Get())
                nState = pEntry->tState.Get()->GetState();
            if (!((nState - 1) & ~3) && nState != 3)
            {
                if (pEntry->tOnTop.Get())
                {
                    void* pArg = pContext;
                    nState = pEntry->tOnTop.Get()->Run(&pArg);
                    if (nState != pEntry->nState)
                        pEntry->nState = nState;
                }
            }
            if (pEntry->tOnPop.Get())
            {
                void* pArg = pContext;
                nState = pEntry->tOnPop.Get()->Run(&pArg);
                if (nState != pEntry->nState)
                    pEntry->nState = nState;
            }
            if (nState & ~4)
                return;
        }

        unsigned long long* pBegin = static_cast<unsigned long long*>(g_0000000141D1EFA0);
        unsigned long long* pEnd = pBegin + g_0000000141D1EFA8;
        unsigned long long* pAt = Find(pBegin, pEnd, nKey);
        if (pAt != pEnd)
        {
            for (unsigned long long* p = pAt + 1; p != pEnd; ++p)
            {
                Entry_140C3B040* pLater = static_cast<Entry_140C3B040*>(sub_0000000140C3A5C0(*p));
                if (pLater && Find(pLater->pChildren, pLater->pChildren + pLater->nChildren, nKey) != pLater->pChildren + pLater->nChildren)
                    goto Pop;
            }
        }
        pAt = Find(pBegin, pEnd, nKey);
        if (pAt != pEnd)
        {
            memcpy(pAt, pAt + 1, (pEnd - (pAt + 1)) * sizeof(unsigned long long));
            --g_0000000141D1EFA8;
        }
    Pop:
        memcpy(pSlot, pTop, (static_cast<unsigned long long*>(g_0000000141D1ED60) + g_0000000141D1ED68 - pTop) * sizeof(unsigned long long));
        --g_0000000141D1ED68;
        pTop = pSlot;
    }
}
