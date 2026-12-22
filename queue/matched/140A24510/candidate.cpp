#include <string.h>
#include <algorithm>

template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

struct Binding_140A24510
{
    unsigned int nFirst;                    // 0x00
    unsigned int nCount;                    // 0x04
};

struct Layout_140A24510
{
    unsigned int nUnknown00;                // 0x00
    unsigned char nSet;                     // 0x04
    char aPad05[3];
    Binding_140A24510 aBindings[1];         // 0x08
};

struct Item_140A24510
{
    unsigned char nSet;                     // 0x00
    unsigned char nBinding;                 // 0x01
    char aPad02[2];
    unsigned int nFirst;                    // 0x04
    unsigned int nOffset;                   // 0x08
    unsigned int nCount;                    // 0x0C
};

struct Group_140A24510
{
    Item_140A24510* pItems;                 // 0x00
    unsigned int nItems;                    // 0x08
    char aPad0C[0xC];
};

struct Range_140A24510
{
    unsigned int nStart;                    // 0x00
    unsigned int nCount;                    // 0x04
};

// For each group, works out the smallest slot range its items cover through the matching layouts' bindings.
// 0x0000000140A24510
void sub_0000000140A24510(Range_140A24510* pRanges, unsigned int nGroups, Group_140A24510* pGroups, unsigned long long nLayouts, Layout_140A24510** ppLayouts)
{
    memset(pRanges, 0, nGroups * sizeof(Range_140A24510));
    for (unsigned int i = 0; i < nGroups; ++i)
    {
        Group_140A24510* pGroup = &pGroups[i];
        unsigned int nMin = 0xFFFFFFFF;
        unsigned int nMax = 0;
        if (!pGroup->nItems)
            continue;
        for (unsigned int j = 0; j < pGroup->nItems; ++j)
        {
            Item_140A24510* pItem = &pGroup->pItems[j];
            Layout_140A24510* pLayout = nullptr;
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
            Binding_140A24510* pBinding = &pLayout->aBindings[pItem->nBinding];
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
