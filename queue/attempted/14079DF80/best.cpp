#include <new>
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Counted_140775010;
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010
struct Array_140779330;
bool sub_0000000140779330(Array_140779330* pArray, unsigned int nCount);   // 0x0000000140779330

extern int g_0000000141C48F60;   // 0x0000000141C48F60

// A counted text's block.
struct Text_14079E170
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

// A counted text.
struct String_14079E170
{
    Text_14079E170* pText;                  // 0x00

    __forceinline String_14079E170() : pText(nullptr) {}
    __forceinline String_14079E170(const String_14079E170& t) : pText(t.pText)
    {
        if (pText)
            _InterlockedIncrement(&pText->nRefs);
    }
    __forceinline ~String_14079E170()
    {
        if (pText && _InterlockedExchangeAdd(&pText->nRefs, -1) == 1)
            Free(pText);
    }
    static __forceinline void Free(Text_14079E170* p)
    {
        p->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(p, 0);
        else
            sub_0000000140771F10(p, 0);
    }
    static __forceinline void Drop(Text_14079E170* p)
    {
        if (_InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            Free(p);
    }
};

struct Index_14079DF80
{
    int nIndex;

    Index_14079DF80(int n) : nIndex(n) {}
    Index_14079DF80(const Index_14079DF80& t) : nIndex(t.nIndex) {}
    bool IsValid() const { return nIndex != g_0000000141C48F60; }
};

// A growable array of texts: grown by half plus 8 when full.
struct Array_14079DF80
{
    String_14079E170* pData;                // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline void Clear()
    {
        sub_0000000140775010((Counted_140775010**)pData, 0, nSize);
        nSize = 0;
    }
    __forceinline Index_14079DF80 Add()
    {
        unsigned int nIndex = nSize;
        unsigned int nNewSize = nIndex + 1;
        if (nIndex >= nCapacity)
        {
            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return g_0000000141C48F60;
            }
            if (!sub_0000000140779330((Array_140779330*)this, nGrow))
                return g_0000000141C48F60;
        }
        nSize = nNewSize;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) String_14079E170();
        return nIndex;
    }
    __forceinline String_14079E170& At(unsigned int i) { return pData[i]; }
    __forceinline String_14079E170& Last() { return pData[nSize - 1]; }
    __forceinline void Remove() { String_14079E170 tDropped(Pop()); }
    __forceinline String_14079E170 Pop()
    {
        const unsigned int nEnd = nSize;
        const unsigned int nLast = nEnd - 1;
        String_14079E170 tLast(pData[nLast]);
        sub_0000000140775010((Counted_140775010**)pData, nLast, nEnd);
        nSize = nLast;
        return tLast;
    }
};

struct Enum_14079E170;
unsigned int sub_000000014079E170(const char* pText, unsigned int nLength, unsigned int nType, unsigned int* pFlags, String_14079E170* pValue, const Enum_14079E170* pEnum);   // 0x000000014079E170

__forceinline bool IsSpace(char c) { return (unsigned char)(c - 1) <= 0x1F; }

// Reads a list of texts in braces. Returns the number of characters read, 0 on an error.
// 0x000000014079DF80
unsigned int sub_000000014079DF80(const char* pText, unsigned int nLength, unsigned int nType, unsigned int* pFlags, Array_14079DF80* pValues, const Enum_14079E170* pEnum)
{
    if (pText[0] != '{')
        return 0;
    unsigned int nRead = 1;
    pValues->Clear();
    while (pText[nRead] && pText[nRead] != '}')
    {
        while (IsSpace(pText[nRead]))
            ++nRead;
        const char* const pItem = pText + nRead;
        if (*pItem == '}')
            break;
        if (!pValues->Add().IsValid())
            return 0;
        // the third argument isn't in the original and its value isn't known
        const unsigned int nItem = sub_000000014079E170(pItem, nLength - nRead, 0, pFlags, &pValues->Last(), pEnum);
        if (!nItem)
        {
            pValues->Pop();
            return 0;
        }
        nRead += nItem;
        while (IsSpace(pText[nRead]))
            ++nRead;
        if (pText[nRead] == ',')
            ++nRead;
    }
    return nRead;
}
