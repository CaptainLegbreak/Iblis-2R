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

struct String_14089C960;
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
    __forceinline String_14089C960& operator=(const String_14089C960& tOther)
    {
        if (this != &tOther)
        {
            if ((long long)nCapacity >= 0)
            {
                if (pData)
                    reinterpret_cast<GlobalAllocator_14089C960*>(&g_0000000141C1DCD0)->Free(pData);
                pData = nullptr;
            }
            sub_000000014089CD70(this, &tOther);
        }
        return *this;
    }
    __forceinline ~String_14089C960()
    {
        if ((long long)nCapacity >= 0 && pData)
            reinterpret_cast<GlobalAllocator_14089C960*>(&g_0000000141C1DCD0)->Free(pData);
    }
};

struct Element_14089C900
{
    int nKey;                                   // 0x00
    String_14089C960 tValue;                    // 0x08
};

struct Range_14089CBA0
{
    Element_14089C900* pFirst;
    Element_14089C900* pLast;
};

struct Array_14089CE90
{
    Element_14089C900* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Range_14089CBA0 sub_000000014089CBA0(Element_14089C900* pWhere);   // 0x000000014089CBA0
};

// Inserts a copy of an element before `pWhere` and returns it: 0x14089CBA0 opens the gap, and the copy is built
// in place when the gap is at the end, or assigned over the moved-from slot otherwise.
// 0x000000014089CA60
Element_14089C900* sub_000000014089CA60(Array_14089CE90* pArray, Element_14089C900* pWhere, const Element_14089C900* pElement)
{
    long long nIndex = pWhere - pArray->pData;
    auto [pFirst, pLast] = pArray->sub_000000014089CBA0(pWhere);
    if (pFirst == pLast)
    {
        new (pLast) Element_14089C900(*pElement);
    }
    else
    {
        Element_14089C900 tCopy(*pElement);
        pFirst->nKey = tCopy.nKey;
        pFirst->tValue = tCopy.tValue;
    }
    return pArray->pData + nIndex;
}
