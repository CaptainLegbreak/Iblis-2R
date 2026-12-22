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

struct Element_14090DF20;
struct Array_14090E4B0;
struct String_14090DF80;

void* sub_000000014090E4B0(Array_14090E4B0* pArray, unsigned long long nMinCapacity);   // 0x000000014090E4B0
void sub_000000014090E520(Element_14090DF20* pFirst, Element_14090DF20* pLast, void* pTo);   // 0x000000014090E520
void sub_000000014090DF20(Element_14090DF20* pFirst, Element_14090DF20* pLast);   // 0x000000014090DF20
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
};

struct Element_14090DF20
{
    int nKey;                                   // 0x00
    String_14090DF80 tValue;                    // 0x08
};

struct Array_14090E4B0
{
    Element_14090DF20* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nMin)
    {
        if (nMin <= nCapacity)
            return;
        Element_14090DF20* pNew = static_cast<Element_14090DF20*>(sub_000000014090E4B0(this, nMin));
        sub_000000014090E520(pData, pData + nSize, pNew);
        sub_000000014090DF20(pData, pData + nSize);
        if (!bNotOwned && pData)
            reinterpret_cast<GlobalAllocator_14090DF80*>(&g_0000000141D0CEA0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
    }
};

// Appends a copy of an element and returns it.
// 0x000000014090DF80
Element_14090DF20* sub_000000014090DF80(Array_14090E4B0* pArray, const Element_14090DF20* pElement)
{
    if (pArray->nSize == pArray->nCapacity)
        pArray->Reserve(pArray->nCapacity + 1);
    Element_14090DF20* pSlot = pArray->pData + pArray->nSize;
    new (pSlot) Element_14090DF20(*pElement);
    ++pArray->nSize;
    return pSlot;
}
