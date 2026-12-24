// Runs the check at 0x1408C6360 and, in mode 1, adds the event's count weighted by its kind to two totals.
struct Event_1408C5470 { int unk0x00; int nCount; unsigned char pad08[0x50]; int nKind; };
struct Tracker_1408C5470 { unsigned char pad[0x5F9]; bool bOtherKind; unsigned char pad33A[2]; int nTotalA; int nTotalB; int nMode; };
bool sub_00000001408C6970(Tracker_1408C5470* pTracker, Event_1408C5470* pEvent);   // 0x00000001408C6970

inline void Accumulate_1408C5470(Tracker_1408C5470* pTracker, int nWeightB, int nWeightA, const Event_1408C5470* pEvent)
{
    pTracker->nTotalA += pEvent->nCount * nWeightA;
    pTracker->nTotalB += pEvent->nCount * nWeightB;
}

// 0x00000001408C5470
// non-original: __restrict, gives the original's order of loads and stores
bool sub_00000001408C5470(Tracker_1408C5470* __restrict pTracker, Event_1408C5470* pEvent)
{
    pTracker->bOtherKind |= pEvent->nKind != 5;
    if (!sub_00000001408C6970(pTracker, pEvent))
        return false;
    if (pTracker->nMode == 1)
    {
        int nWeightB;
        int nWeightA;
        if ((1 << pEvent->nKind) & 0x2F)
        {
            nWeightA = 4;
            nWeightB = 6;
        }
        else if (pEvent->nKind - 4 == 0)
        {
            nWeightA = 6;
            nWeightB = 12;
        }
        else
        {
            nWeightA = 0;
            nWeightB = 0;
        }
        Accumulate_1408C5470(pTracker, nWeightB, nWeightA, pEvent);
    }
    return true;
}
