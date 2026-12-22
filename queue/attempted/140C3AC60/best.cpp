#include <algorithm>
struct Module_140C3AC60
{
    char unk0x000[0x118];
    unsigned long long* pDependencies;      // 0x118
    unsigned long long nDependencies;       // 0x120
    char unk0x128[0x158 - 0x128];
    int nState;                             // 0x158
};

// The modules in start order: a fixed array the list does not own.
struct List_140C3AC60
{
    unsigned long long* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;

    unsigned long long* begin() { return pData; }
    unsigned long long* end() { return pData + nSize; }
    static __forceinline unsigned long long* Find(unsigned long long* pFirst, unsigned long long* pLast, const unsigned long long& nKey)
    {
        for (; pFirst != pLast; ++pFirst)
        {
            if (*pFirst == nKey)
                break;
        }
        return pFirst;
    }
    static __forceinline unsigned long long* Find2(unsigned long long* pFirst, unsigned long long* const& pLast, const unsigned long long& nKey)
    {
        while (pFirst != pLast && !(*pFirst == nKey))
            ++pFirst;
        return pFirst;
    }
    struct It { unsigned long long* p; };
    struct Range { unsigned long long* a; unsigned long long* b; };
    static __forceinline It FindI(It a, It b, const unsigned long long& nKey) { for (; a.p != b.p; ++a.p) if (*a.p == nKey) break; return a; }
    static __forceinline unsigned long long* FindR(const Range& r, const unsigned long long& nKey) { unsigned long long* p = r.a; for (; p != r.b; ++p) if (*p == nKey) break; return p; }
    static __forceinline unsigned long long* FindR2(Range r, const unsigned long long& nKey) { for (; r.a != r.b; ++r.a) if (*r.a == nKey) break; return r.a; }
    static __forceinline unsigned long long* Find3(unsigned long long* pFirst, unsigned long long* pLast, const unsigned long long& nKey)
    {
        while (pFirst != pLast)
        {
            if (*pFirst == nKey)
                return pFirst;
            ++pFirst;
        }
        return pLast;
    }
    __forceinline bool Contains(const unsigned long long& nKey)
    {
        Range r = { begin(), end() }; return FindR2(r, nKey) != r.b;
    }
    __forceinline int PushUnique(const unsigned long long& nKey)
    {
        int nError = 0;
        if (!Contains(nKey))
        {
            if (nSize < nCapacity)
            {
                *end() = nKey;
                ++nSize;
            }
            else
                nError = 8;
        }
        return nError;
    } 
};
extern List_140C3AC60 g_0000000141D1EFA0;   // 0x0000000141D1EFA0
// iblis: differs the pointer, the count and the capacity are one list here

void* sub_0000000140C3A5C0(unsigned long long nKey);   // 0x0000000140C3A5C0

// Puts a module after the modules it depends on in the start order. Returns 0, 2 for an unknown module, or 8 when
// the list is full.
// 0x0000000140C3AC60
int sub_0000000140C3AC60(unsigned long long nKey)
{
    Module_140C3AC60* pModule = (Module_140C3AC60*)sub_0000000140C3A5C0(nKey);
    if (!pModule)
        return 2;
    int nResult = 0;
    if (g_0000000141D1EFA0.Contains(nKey) && pModule->nState != 4)
        return nResult;
    for (int i = 0; i < pModule->nDependencies; ++i)
    {
        unsigned long long nDependency = pModule->pDependencies[i];
        if (nDependency != nKey)
        {
            nResult = sub_0000000140C3AC60(nDependency);
            if (nResult)
                return nResult;
        }
    }
    if (nResult == 0)
        return g_0000000141D1EFA0.PushUnique(nKey);
    return nResult;
    
}
