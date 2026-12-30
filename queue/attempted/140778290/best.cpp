#include <intrin.h>
#include <atomic>
struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }
struct Packed
{
    unsigned int nLength : 30;
    unsigned int bUnknown30 : 1;
    unsigned int bElsewhere : 1;
};
struct RefObject_000000014152B9A0
{
    virtual void Destroy(int bFree);        // 0x00
    volatile long nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    int n14;
    unsigned int nCapacity;                 // 0x18
    int n1C;
    union { char aText[16]; char* pText; }; // 0x20: the characters, or the address of them

};
// The length of a shared text, 0 for none.
__forceinline unsigned int Length_140778290(const RefObject_000000014152B9A0* p) { return p ? p->nLength & 0x3FFFFFFF : 0; }
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_140778290(const RefObject_000000014152B9A0* p)
{
    const char* pText = nullptr;
    if (p)
    {
        pText = p->aText;
        if (p->nLength < 0)
            pText = p->pText;
    }
    return pText;
}
struct Label_140778290;
void sub_0000000140775600(Label_140778290* pLabel, const char* szText, int nLength);   // 0x0000000140775600
// iblis: differs the last argument is the length of the text here
struct Label_140778290
{
    int nValue;
    __forceinline Label_140778290() : nValue(0) {}
    __forceinline Label_140778290(const RefObject_000000014152B9A0* p)
    {
        const unsigned int n = Length_140778290(p);
        const char* const sz = Data_140778290(p);
        sub_0000000140775600(this, sz, n);
    }
    __forceinline Label_140778290(const char* szText, int nLength) { sub_0000000140775600(this, szText, nLength); }
};
// What an entry is called and two numbers of it.
struct Triple_140779200
{
    Label_140778290 tLabel;                         // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    __forceinline Triple_140779200() : n04(-1), n08(1) {}
};
struct TripleArray_140779200;
bool sub_0000000140779200(TripleArray_140779200* pArray, unsigned int nCount);   // 0x0000000140779200
struct TripleArray_140779200
{
    Triple_140779200* pData;                // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    typedef Triple_140779200 T;
    __forceinline T& operator[](long long n) { return pData[n]; }
    static __forceinline void Fill(T* p, unsigned long long nEnd, long long n)
    {
        for (; n < 0; ++n)
            new (&p[nEnd + n], Place()) T();
    }
    static __forceinline void Fill2(T* p, long long n)
    {
        for (; n < 0; ++n)
            new (&p[n], Place()) T();
    }
    static __forceinline void Fill3(T* p, unsigned long long nEnd, int n)
    {
        for (; n < 0; ++n)
            new (&p[nEnd + n], Place()) T();
    }
    static __forceinline void Fill4(T* p, unsigned int nEnd, int n)
    {
        for (int i = n; i < 0; ++i)
            new (p + nEnd + i, Place()) T();
    }
    static __forceinline unsigned int More(unsigned int n) { return n == 0 ? 8 : n + n / 2 + 8; }
    __forceinline bool Set(unsigned int nCount) { return sub_0000000140779200(this, nCount); }
    __forceinline bool Room(unsigned int nCount)
    {
        if (nCapacity == 0)
        {
            if (!Set(nCount))
                return false;
        }
        else if (nCount > nCapacity)
        {
            unsigned int nNew;
            if (nCount == 0)
                nNew = 8;
            else
            {
                nNew = nCount + nCount / 2 + 8;
                if (nNew < nCount)
                    return false;
            }
            if (!Set(nNew))
                return false;
        }
        return true;
    }
    __forceinline bool Resize(unsigned int nCount)
    {
        const unsigned int nOld = nSize;
        if (nCount > nOld)
        {
            if (!Room(nCount))
                return false;
            T* const pNew = pData;
            unsigned long long n = nCount;
            for (int i = nOld - nCount; i < 0; ++i)
                new (&pNew[n + i], Place()) T();
        }
        nSize = nCount;
        return true;
    }
};
struct Entry_140778290
{
    char aUnknown00[0x50];
    RefObject_000000014152B9A0* pName;      // 0x50
    int n58;                                // 0x58
    int n5C;                                // 0x5C
};
struct Object_140778290
{
    char aUnknown00[0x70];
    Entry_140778290** ppEntries;                    // 0x70
    unsigned int nEntries;                  // 0x78

    bool List(TripleArray_140779200& tList) const;
};
// Lists what every entry is called, with two numbers of each.
// 0x0000000140778290
bool Object_140778290::List(TripleArray_140779200& tList) const
{
    if (!tList.Resize(nEntries))
        return false;
    const unsigned int nCount = tList.nSize;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Entry_140778290* const pEntry = ppEntries[i];
        Triple_140779200& t = tList.pData[i];
        if (pEntry)
        {
            t.tLabel = Label_140778290(pEntry->pName);
            t.n04 = pEntry->n58;
            t.n08 = pEntry->n5C;
        }
    }
    return true;
}
