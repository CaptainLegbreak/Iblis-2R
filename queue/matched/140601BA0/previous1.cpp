// Turns the switch's item on the target on or off: when the switch can act, finds the target item with the switch's
// id and gives it 1 or 0, either at once (no duration) or as a goal with a rate of 1/duration.
#include <math.h>

template <class It, class Pred> It FindIf_140601BA0(It pFirst, It pLast, Pred tPred)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (tPred(*pFirst))
            break;
    }
    return pFirst;
}

struct Item_140601BA0
{
    char unk0x00[0x10];
    float fCurrent;                         // 0x10
    float fTarget;                          // 0x14
    float fRate;                            // 0x18
    int nId;                                // 0x1C
    char unk0x20[0x48 - 0x20];
};

struct Target_140601BA0
{
    char unk0x00[0x30];
    Item_140601BA0* pItems;                 // 0x30
    long long nItems;                       // 0x38
};

struct Switch_140601BA0
{
    char unk0x00[0x04];
    int nId;                                // 0x04
};

bool sub_00000001405FD4E0(Switch_140601BA0* pSwitch);   // 0x00000001405FD4E0

// 0x0000000140601BA0
void sub_0000000140601BA0(Switch_140601BA0* pSwitch, bool bOn, Target_140601BA0** ppTarget, float fDuration)
{
    if (!sub_00000001405FD4E0(pSwitch))
        return;

    const float fValue = bOn ? 1.0f : 0.0f;
    Target_140601BA0* pTarget = *ppTarget;
    const float fRate = fabsf(fDuration) > 1.17549435e-35f ? 1.0f / fDuration : 0.0f;
    Item_140601BA0* pEnd = (*ppTarget)->pItems + pTarget->nItems;
    Item_140601BA0* pIt = FindIf_140601BA0(pTarget->pItems, pEnd, [&](const Item_140601BA0& tItem) { return tItem.nId == pSwitch->nId; });
    if (pIt != pEnd)
    {
        pIt->fTarget = fValue;
        if (0.0f >= fRate)
            pIt->fCurrent = fValue;
        else
            pIt->fRate = fRate;
    }
}
