// Reads a list of block links in braces, "{$1234, $5678}", into an array of references. Returns the number of characters
// read up to the closing brace, 0 on an error (the entry being read is taken off again).
#include <intrin.h>
struct RefCounted_1407F7DC0
{
    virtual void v0();
    virtual void Destroy();
    volatile long nRefs;                    // 0x08
};
struct Array_1407EA450;
bool sub_00000001407EA450(Array_1407EA450* pThis, unsigned int nCapacity);   // 0x00000001407EA450
extern int g_0000000141D38140;   // 0x0000000141D38140
unsigned int sub_00000001408176E0_ParseLink(const char* pText, unsigned int nLength, void*, unsigned int* pUid, unsigned int* pErrors);   // 0x00000001408176E0

struct Ref_140812810
{
    RefCounted_1407F7DC0* p;

    __forceinline Ref_140812810(const Ref_140812810& t) : p(t.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    __forceinline ~Ref_140812810()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};
struct Array_1407F7DC0
{
    RefCounted_1407F7DC0** pData;           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    void Clear();   // 0x00000001407F7DC0
    __forceinline bool Grow(unsigned int nNeeded)
    {
        const unsigned int nNew = nNeeded == 0 ? nNeeded + 8 : nNeeded + 8 + (nNeeded >> 1);
        if (nNew < nNeeded)
            return false;
        return sub_00000001407EA450((Array_1407EA450*)this, nNew);
    }
    __forceinline int Append()
    {
        const unsigned int nAt = nCount;
        const unsigned int nNew = nAt + 1;
        if (nAt >= nCapacity && !Grow(nNew))
            return g_0000000141D38140;
        nCount = nNew;
        RefCounted_1407F7DC0** p = &pData[nAt];
        if (p)
            *p = nullptr;
        return nAt;
    }
    __forceinline RefCounted_1407F7DC0** Last()
    {
        const unsigned long long nAt = (nCount - 1) * 8ull;
        return (RefCounted_1407F7DC0**)((char*)pData + nAt);
    }
    __forceinline Ref_140812810 Pop()
    {
        const unsigned long long nOld = nCount;
        const unsigned int nLast = (unsigned int)nOld - 1;
        Ref_140812810 tLast(((Ref_140812810*)pData)[nLast]);
        RefCounted_1407F7DC0* pOld = pData[nOld - 1];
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

// 0x0000000140812810
unsigned int sub_0000000140812810(const char* pText, unsigned int nLength, void* pLoader, unsigned int* pErrors, Array_1407F7DC0* pLinks)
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
        if (pLinks->Append() == g_0000000141D38140)
            return 0;
        const unsigned int nRead = sub_00000001408176E0_ParseLink(pStart, nLength - i, nullptr, (unsigned int*)pLinks->Last(), pErrors);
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
