// Reads a list of block links in braces, "{$1234, $5678}", into an array of references. Returns the number of characters
// read up to the closing brace, 0 on an error (the entry being read is taken off again).
#include <intrin.h>
struct RefCounted_140786CA0
{
    virtual void v0();
    virtual void Destroy();
    volatile long nRefs;                    // 0x08
};
struct Array_140779330;
bool sub_0000000140779330(Array_140779330* pThis, unsigned int nCapacity);   // 0x0000000140779330
extern int g_0000000141C48F60;   // 0x0000000141C48F60
unsigned int sub_00000001407A65C0_ParseLink(const char* pText, unsigned int nLength, void*, unsigned int* pUid, unsigned int* pErrors);   // 0x00000001407A65C0

struct Ref_1407A16F0
{
    RefCounted_140786CA0* p;

    __forceinline Ref_1407A16F0(const Ref_1407A16F0& t) : p(t.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    __forceinline ~Ref_1407A16F0()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};
struct Array_140786CA0
{
    RefCounted_140786CA0** pData;           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    void Clear();   // 0x0000000140786CA0
    __forceinline bool Grow(unsigned int nNeeded)
    {
        const unsigned int nNew = nNeeded == 0 ? nNeeded + 8 : nNeeded + 8 + (nNeeded >> 1);
        if (nNew < nNeeded)
            return false;
        return sub_0000000140779330((Array_140779330*)this, nNew);
    }
    __forceinline int Append()
    {
        const unsigned int nAt = nCount;
        const unsigned int nNew = nAt + 1;
        if (nAt >= nCapacity && !Grow(nNew))
            return g_0000000141C48F60;
        nCount = nNew;
        RefCounted_140786CA0** p = &pData[nAt];
        if (p)
            *p = nullptr;
        return nAt;
    }
    __forceinline RefCounted_140786CA0** Last()
    {
        const unsigned long long nAt = (nCount - 1) * 8ull;
        return (RefCounted_140786CA0**)((char*)pData + nAt);
    }
    __forceinline Ref_1407A16F0 Pop()
    {
        const unsigned long long nOld = nCount;
        const unsigned int nLast = (unsigned int)nOld - 1;
        Ref_1407A16F0 tLast(((Ref_1407A16F0*)pData)[nLast]);
        RefCounted_140786CA0* pOld = pData[nOld - 1];
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
            pOld->Destroy();
        nCount = nLast;
        return tLast;
    }
};
static __forceinline bool IsSpace(char c)
{
    return (unsigned char)(c - 1) <= 0x1F;
}

// 0x00000001407A16F0
unsigned int sub_00000001407A16F0(const char* pText, unsigned int nLength, void* pLoader, unsigned int* pErrors, Array_140786CA0* pLinks)
{
    unsigned int i = 0;
    if (pText[i] != '{')
        return 0;
    ++i;
    pLinks->Clear();
    while (pText[i])
    {
        if (pText[i] == '}')
            return i;
        while (IsSpace(pText[i]))
            ++i;
        const char* pStart = pText + i;
        if (*pStart == '}')
            return i;
        if (pLinks->Append() == g_0000000141C48F60)
            return 0;
        const unsigned int nRead = sub_00000001407A65C0_ParseLink(pStart, nLength - i, nullptr, (unsigned int*)pLinks->Last(), pErrors);
        if (!nRead)
        {
            pLinks->Pop();
            return 0;
        }
        i += nRead;
        while (IsSpace(pText[i]))
            ++i;
        if (pText[i] == ',')
            ++i;
    }
    return i;
}
