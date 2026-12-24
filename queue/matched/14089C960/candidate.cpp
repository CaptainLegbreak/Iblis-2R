// iblis: std:c++17
#include <new>

struct GlobalAllocator_14089C960
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_14089C900;
struct Array_14089CE90;
struct String_14089C960;

void* sub_000000014089CE90(Array_14089CE90* pArray, unsigned long long nMinCapacity);   // 0x000000014089CE90
void sub_000000014089CF00(Element_14089C900* pFirst, Element_14089C900* pLast, void* pTo);   // 0x000000014089CF00
void sub_000000014089C900(Element_14089C900* pFirst, Element_14089C900* pLast);   // 0x000000014089C900
void sub_000000014089CD70(String_14089C960* pThis, const String_14089C960* pOther);   // 0x000000014089CD70



// Four 8-byte entries of room inside the object; the capacity's top bit marks storage that is not owned.
struct String_14089C960
{
    void* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    unsigned long long aBuffer[4];              // 0x18

    __forceinline String_14089C960(const String_14089C960& tOther)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x8000000000000004ull;
        sub_000000014089CD70(this, &tOther);
    }
};

struct Element_14089C900
{
    int nKey;                                   // 0x00
    String_14089C960 tValue;                    // 0x08
};

struct Array_14089CE90
{
    Element_14089C900* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nMin)
    {
        if (nMin <= nCapacity)
            return;
        Element_14089C900* pNew = static_cast<Element_14089C900*>(sub_000000014089CE90(this, nMin));
        sub_000000014089CF00(pData, pData + nSize, pNew);
        sub_000000014089C900(pData, pData + nSize);
        if (!bNotOwned && pData)
            reinterpret_cast<GlobalAllocator_14089C960*>(&g_0000000141C1DCD0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
    }
};

// Appends a copy of an element and returns it.
// 0x000000014089C960
Element_14089C900* sub_000000014089C960(Array_14089CE90* pArray, const Element_14089C900* pElement)
{
    if (pArray->nSize == pArray->nCapacity)
        pArray->Reserve(pArray->nCapacity + 1);
    Element_14089C900* pSlot = pArray->pData + pArray->nSize;
    new (pSlot) Element_14089C900(*pElement);
    ++pArray->nSize;
    return pSlot;
}
