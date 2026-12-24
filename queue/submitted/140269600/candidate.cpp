#include <string.h>
#include <new>
struct D2Object1402691B0Strc;
D2Object1402691B0Strc* sub_00000001402691B0(D2Object1402691B0Strc* pObject);   // 0x00000001402691B0
struct Slot_140269600
{
    unsigned long long n0;                  // 0x00
    void* p8;                               // 0x08
    void* p10;                              // 0x10

    Slot_140269600() { sub_00000001402691B0(reinterpret_cast<D2Object1402691B0Strc*>(this)); }
};
struct Element_140269600
{
    int nId = -1;                           // 0x00
    bool bUsed = false;                     // 0x04
    Slot_140269600 aSlots[8];               // 0x08
};
struct Grow_000000014024F9B0;
void sub_000000014024F9B0(Grow_000000014024F9B0* pArray, unsigned long long nCount);   // 0x000000014024F9B0
struct Array_140269600
{
    Element_140269600* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Erase(Element_140269600* pFirst, Element_140269600* pLast)
    {
        if (pFirst != pLast)
        {
            Element_140269600* pEnd = pData + nSize;
            auto nCount = pEnd - pLast;
            memcpy(pFirst, pLast, nCount * sizeof(Element_140269600));
            nSize = pFirst + nCount - pData;
        }
    }
    void Resize(unsigned long long nNew)
    {
        if (nNew < nSize)
            Erase(pData + nNew, pData + nSize);
        else if (nNew > nSize)
        {
            sub_000000014024F9B0(reinterpret_cast<Grow_000000014024F9B0*>(this), nNew);
            Element_140269600* p = pData + nSize;
            Element_140269600* pEnd = pData + nNew;
            while (p != pEnd)
            {
                new (p) Element_140269600();
                ++p;
            }
            nSize = nNew;
        }
    }
};
struct Context_140269600
{
    void* pUnused;                          // 0x00
    Array_140269600* pArray;                // 0x08
};
// Gives the array as many elements as asked for and returns them.
// 0x0000000140269600
Element_140269600* sub_0000000140269600(Context_140269600* pContext, const unsigned long long* pCount)
{
    pContext->pArray->Resize(*pCount);
    return pContext->pArray->pData;
}
