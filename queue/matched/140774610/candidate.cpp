#include <intrin.h>
#include <atomic>

struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }


struct Array_140775090 { void* pData; unsigned int nSize; unsigned int nCapacity; };
bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090
struct Counted_140775010;
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Index_140FADA00 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Body_140774610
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
    Body_140774610* p;

    Ref() {}
    explicit Ref(Ref* pFrom) : p(nullptr)
    {
        p = pFrom->p;
        pFrom->p = nullptr;
    }
    ~Ref()
    {
        Body_140774610* pBody = p;
        if (pBody && (*(std::atomic<long>*)&pBody->nRefs)-- == 1)
        {
            pBody->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pBody, 0);
            else
                sub_0000000140771F10(pBody, 0);
        }
    }
};
Ref* sub_00000001407747C0(Ref* pOut, const char* pText, int nStart, int nEnd);   // 0x00000001407747C0

struct RefArray_140774610
{
    Ref* pData;                             // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline void Clear()
    {
        sub_0000000140775010(reinterpret_cast<Counted_140775010**>(pData), 0, nSize);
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
        return sub_0000000140775090(reinterpret_cast<Array_140775090*>(this), nGrow);
    }
    __forceinline Index_140FADA00 Append(Ref* pRef)
    {
        const unsigned int nIndex = nSize;
        const unsigned int nNew = nIndex + 1;
        if (nIndex >= nCapacity)
        {
            if (!Grow(nNew))
                return (*(Index_140FADA00*)&g_0000000141C48F60);
        }
        Ref* pItems = pData;
        nSize = nNew;
        new (&pItems[nIndex], Place()) Ref(pRef);
        Index_140FADA00 tIndex = { (int)nIndex };
        return tIndex;
    }
};

// Splits a text at a separator into an array of texts; empty parts are left out.
// 0x0000000140774610
bool sub_0000000140774610(const Ref* pText, char cSeparator, RefArray_140774610* pParts)
{
    pParts->Clear();
    Body_140774610* pBody = pText->p;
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
                    bFailed = pParts->Append(sub_00000001407747C0(&tPart, pStart, 0, (int)(p - pStart))).nValue == (*(Index_140FADA00*)&g_0000000141C48F60).nValue;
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
