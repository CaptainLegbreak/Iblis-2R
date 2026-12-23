#include <intrin.h>
#include <atomic>

struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }


struct Array_1407E61B0 { void* pData; unsigned int nSize; unsigned int nCapacity; };
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0
struct Counted_1407E6130;
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd);   // 0x00000001407E6130
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Index_141031CD0 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "none" index as an object of the index class, which this unit returns by value

struct Body_1407E5730
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
    unsigned int unk0x0C;
    unsigned int nSize : 30;                // 0x10
    unsigned int bUnknown : 1;
    unsigned int bExternal : 1;
    char unk0x14[0x0C];
    union { char aLocal[1]; char* pExternal; };   // 0x20

    const char* Data() const { return bExternal ? pExternal : aLocal; }
    bool IsEmpty() const
    {
        const char* pData = Data();
        return !pData || !*pData;
    }
    int Size() const { return nSize; }
};
struct Ref
{
    Body_1407E5730* p;

    Ref() {}
    explicit Ref(Ref* pFrom) : p(nullptr)
    {
        p = pFrom->p;
        pFrom->p = nullptr;
    }
    ~Ref()
    {
        Body_1407E5730* pBody = p;
        if (pBody && (*(std::atomic<long>*)&pBody->nRefs)-- == 1)
        {
            pBody->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pBody, 0);
            else
                sub_00000001407E3030(pBody, 0);
        }
    }
};
Ref* sub_00000001407E58E0(Ref* pOut, const char* pText, int nStart, int nEnd);   // 0x00000001407E58E0

struct RefArray_1407E5730
{
    Ref* pData;                             // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline void Clear()
    {
        sub_00000001407E6130(reinterpret_cast<Counted_1407E6130**>(pData), 0, nSize);
        nSize = 0;
    }
    __forceinline bool Grow(unsigned int nCount)
    {
        unsigned int nGrow;
        if (!nCount)
            nGrow = nCount + 8;
        else
        {
            nGrow = nCount + 8 + (nCount >> 1);
            if (nGrow < nCount)
                return false;
        }
        return sub_00000001407E61B0(reinterpret_cast<Array_1407E61B0*>(this), nGrow);
    }
    __forceinline Index_141031CD0 Append(Ref* pRef)
    {
        const unsigned int nIndex = nSize;
        const unsigned int nNew = nIndex + 1;
        if (nIndex >= nCapacity)
        {
            if (!Grow(nNew))
                return (*(Index_141031CD0*)&g_0000000141D38140);
        }
        Ref* pItems = pData;
        nSize = nNew;
        new (&pItems[nIndex], Place()) Ref(pRef);
        Index_141031CD0 tIndex = { (int)nIndex };
        return tIndex;
    }
};

// Splits a text at a separator into an array of texts; empty parts are left out.
// 0x00000001407E5730
bool sub_00000001407E5730(const Ref* pText, char cSeparator, RefArray_1407E5730* pParts)
{
    pParts->Clear();
    Body_1407E5730* pBody = pText->p;
    if (pBody && !pBody->IsEmpty())
    {
        pBody = pText->p;
        _ReadWriteBarrier();   // non-original: keeps the second read of the flags, which the original has
        const char* p = pBody->Data();
        const char* pEnd = p + pBody->Size();
        while (p < pEnd)
        {
            while (*p == cSeparator)
            {
                if (p >= pEnd)
                    break;
                ++p;
            }
            if (*p != cSeparator)
            {
                if (p >= pEnd)
                    break;
                const char* pStart = p;
                while (*p != cSeparator && p < pEnd)
                    ++p;
                bool bFailed;
                {
                    Ref tPart;
                    bFailed = pParts->Append(sub_00000001407E58E0(&tPart, pStart, 0, (int)(p - pStart))).nValue == (*(Index_141031CD0*)&g_0000000141D38140).nValue;
                }
                if (bFailed)
                    return false;
            }
            if (p >= pEnd)
                break;
            ++p;
        }
    }
    return true;
}
