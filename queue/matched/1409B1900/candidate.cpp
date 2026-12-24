#include <string.h>
#include <algorithm>

template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

struct Binding_1409B1900
{
    unsigned int nFirst;                    // 0x00
    unsigned int nCount;                    // 0x04
};

struct Layout_1409B1900
{
    unsigned int nUnknown00;                // 0x00
    unsigned char nSet;                     // 0x04
    char aPad05[3];
    Binding_1409B1900 aBindings[1];         // 0x08
};

struct Item_1409B1900
{
    unsigned char nSet;                     // 0x00
    unsigned char nBinding;                 // 0x01
    char aPad02[2];
    unsigned int nFirst;                    // 0x04
    unsigned int nOffset;                   // 0x08
    unsigned int nCount;                    // 0x0C
};

struct Group_1409B1900
{
    Item_1409B1900* pItems;                 // 0x00
    unsigned int nItems;                    // 0x08
    char aPad0C[0xC];
};

struct Range_1409B1900
{
    unsigned int nStart;                    // 0x00
    unsigned int nCount;                    // 0x04
};

// For each group, works out the smallest slot range its items cover through the matching layouts' bindings.
// 0x00000001409B1900
void sub_00000001409B1900(Range_1409B1900* pRanges, unsigned int nGroups, Group_1409B1900* pGroups, unsigned long long nLayouts, Layout_1409B1900** ppLayouts)
{
    memset(pRanges, 0, nGroups * sizeof(Range_1409B1900));
    for (unsigned int i = 0; i < nGroups; ++i)
    {
        Group_1409B1900* pGroup = &pGroups[i];
        unsigned int nMin = 0xFFFFFFFF;
        unsigned int nMax = 0;
        if (!pGroup->nItems)
            continue;
        for (unsigned int j = 0; j < pGroup->nItems; ++j)
        {
            Item_1409B1900* pItem = &pGroup->pItems[j];
            Layout_1409B1900* pLayout = nullptr;
            for (unsigned int k = 0; k < nLayouts; ++k)
            {
                if (ppLayouts[k] && ppLayouts[k]->nSet == pItem->nSet)
                {
                    pLayout = ppLayouts[k];
                    break;
                }
            }
            if (!pLayout)
                continue;
            Binding_1409B1900* pBinding = &pLayout->aBindings[pItem->nBinding];
            if (!pBinding->nCount)
                continue;
            unsigned int nLow = Max(pItem->nFirst, pBinding->nFirst);
            unsigned int nHigh = Min(pItem->nFirst + pItem->nCount - 1, pBinding->nFirst + pBinding->nCount - 1);
            if (nLow > nHigh)
                continue;
            unsigned int nShift = pItem->nOffset - pItem->nFirst;
            nMin = Min(nMin, nShift + nLow);
            nMax = Max(nMax, nShift + nHigh);
        }
        if (nMin <= nMax)
        {
            pRanges[i].nStart = nMin;
            pRanges[i].nCount = nMax - nMin + 1;
        }
    }
}
