// Runs the check at 0x140937BD0 and, in mode 1, adds the event's count weighted by its kind to two totals.
struct Event_140936350 { int unk0x00; int nCount; unsigned char pad08[0x50]; int nKind; };
struct Tracker_140936350 { unsigned char pad[0x339]; bool bOtherKind; unsigned char pad33A[2]; int nTotalA; int nTotalB; int nMode; };
bool sub_0000000140937BD0(Tracker_140936350* pTracker, Event_140936350* pEvent);   // 0x0000000140937BD0

struct Weights_140936350 { int nA; int nB; };
inline Weights_140936350 GetWeights_140936350(int nKind)
{
    Weights_140936350 tWeights;
    if ((1 << nKind) & 0x2F)
    {
        tWeights.nA = 4;
        tWeights.nB = 6;
    }
    else if ((unsigned)(nKind - 4) < 1)
    {
        tWeights.nA = 6;
        tWeights.nB = 12;
    }
    else
    {
        tWeights.nA = 0;
        tWeights.nB = 0;
    }
    return tWeights;
}

// 0x0000000140936350
bool sub_0000000140936350(Tracker_140936350* pTracker, Event_140936350* pEvent)
{
    pTracker->bOtherKind |= pEvent->nKind != 5;
    if (!sub_0000000140937BD0(pTracker, pEvent))
        return false;
    if (pTracker->nMode == 1)
    {
        Weights_140936350 tWeights = GetWeights_140936350(pEvent->nKind);
        int nCount = pEvent->nCount;
        pTracker->nTotalA += nCount * tWeights.nA;
        pTracker->nTotalB += nCount * tWeights.nB;
    }
    return true;
}
