// iblis: std:c++17
#include <new>

struct GlobalAllocator_14090DF80
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct String_14090DF80;
void sub_000000014090E390(String_14090DF80* pThis, const String_14090DF80* pOther);   // 0x000000014090E390

// Four 8-byte entries of room inside the object; the capacity's top bit marks storage that is not owned.
struct String_14090DF80
{
    void* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    unsigned long long aBuffer[4];              // 0x18

    __forceinline String_14090DF80(const String_14090DF80& tOther)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x8000000000000004ull;
        sub_000000014090E390(this, &tOther);
    }
    __forceinline String_14090DF80& operator=(const String_14090DF80& tOther)
    {
        if (this != &tOther)
        {
            if ((long long)nCapacity >= 0)
            {
                if (pData)
                    reinterpret_cast<GlobalAllocator_14090DF80*>(&g_0000000141D0CEA0)->Free(pData);
                pData = nullptr;
            }
            sub_000000014090E390(this, &tOther);
        }
        return *this;
    }
    __forceinline ~String_14090DF80()
    {
        if ((long long)nCapacity >= 0 && pData)
            reinterpret_cast<GlobalAllocator_14090DF80*>(&g_0000000141D0CEA0)->Free(pData);
    }
};

struct Element_14090DF20
{
    int nKey;                                   // 0x00
    String_14090DF80 tValue;                    // 0x08
};

struct Range_14090E1C0
{
    Element_14090DF20* pFirst;
    Element_14090DF20* pLast;
};

struct Array_14090E4B0
{
    Element_14090DF20* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Range_14090E1C0 sub_000000014090E1C0(Element_14090DF20* pWhere);   // 0x000000014090E1C0
};

// Inserts a copy of an element before `pWhere` and returns it: 0x14090E1C0 opens the gap, and the copy is built
// in place when the gap is at the end, or assigned over the moved-from slot otherwise.
// 0x000000014090E080
Element_14090DF20* sub_000000014090E080(Array_14090E4B0* pArray, Element_14090DF20* pWhere, const Element_14090DF20* pElement)
{
    long long nIndex = pWhere - pArray->pData;
    auto [pFirst, pLast] = pArray->sub_000000014090E1C0(pWhere);
    if (pFirst == pLast)
    {
        new (pLast) Element_14090DF20(*pElement);
    }
    else
    {
        Element_14090DF20 tCopy(*pElement);
        pFirst->nKey = tCopy.nKey;
        pFirst->tValue = tCopy.tValue;
    }
    return pArray->pData + nIndex;
}
