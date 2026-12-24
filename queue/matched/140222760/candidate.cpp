#include <string.h>
#include <new>
struct D2Object1402222D0Strc;
D2Object1402222D0Strc* sub_00000001402222D0(D2Object1402222D0Strc* pObject);   // 0x00000001402222D0
struct Slot_140222760
{
    unsigned long long n0;                  // 0x00
    void* p8;                               // 0x08
    void* p10;                              // 0x10

    Slot_140222760() { sub_00000001402222D0(reinterpret_cast<D2Object1402222D0Strc*>(this)); }
};
struct Element_140222760
{
    int nId = -1;                           // 0x00
    bool bUsed = false;                     // 0x04
    Slot_140222760 aSlots[8];               // 0x08
};
struct Grow_000000014020A610;
void sub_000000014020A610(Grow_000000014020A610* pArray, unsigned long long nCount);   // 0x000000014020A610
struct Array_140222760
{
    Element_140222760* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Erase(Element_140222760* pFirst, Element_140222760* pLast)
    {
        if (pFirst != pLast)
        {
            Element_140222760* pEnd = pData + nSize;
            auto nCount = pEnd - pLast;
            memcpy(pFirst, pLast, nCount * sizeof(Element_140222760));
            nSize = pFirst + nCount - pData;
        }
    }
    void Resize(unsigned long long nNew)
    {
        if (nNew < nSize)
            Erase(pData + nNew, pData + nSize);
        else if (nNew > nSize)
        {
            sub_000000014020A610(reinterpret_cast<Grow_000000014020A610*>(this), nNew);
            Element_140222760* p = pData + nSize;
            Element_140222760* pEnd = pData + nNew;
            while (p != pEnd)
            {
                new (p) Element_140222760();
                ++p;
            }
            nSize = nNew;
        }
    }
};
struct Context_140222760
{
    void* pUnused;                          // 0x00
    Array_140222760* pArray;                // 0x08
};
// Gives the array as many elements as asked for and returns them.
// 0x0000000140222760
Element_140222760* sub_0000000140222760(Context_140222760* pContext, const unsigned long long* pCount)
{
    pContext->pArray->Resize(*pCount);
    return pContext->pArray->pData;
}
