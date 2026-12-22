// Runs the check at 0x140937BD0 and, in mode 1, adds the event's count weighted by its kind to two totals.
struct Event_140936CE0 { int unk0x00; int nCount; unsigned char pad08[0x50]; int nKind; };
struct Tracker_140936CE0 { unsigned char pad[0x5F9]; bool bOtherKind; unsigned char pad33A[2]; int nTotalA; int nTotalB; int nMode; };
bool sub_00000001409381E0(Tracker_140936CE0* pTracker, Event_140936CE0* pEvent);   // 0x00000001409381E0

inline void Accumulate_140936CE0(Tracker_140936CE0* pTracker, int nWeightB, int nWeightA, const Event_140936CE0* pEvent)
{
    pTracker->nTotalA += pEvent->nCount * nWeightA;
    pTracker->nTotalB += pEvent->nCount * nWeightB;
}

// 0x0000000140936CE0
// non-original: __restrict, gives the original's order of loads and stores
bool sub_0000000140936CE0(Tracker_140936CE0* __restrict pTracker, Event_140936CE0* pEvent)
{
    pTracker->bOtherKind |= pEvent->nKind != 5;
    if (!sub_00000001409381E0(pTracker, pEvent))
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
        Accumulate_140936CE0(pTracker, nWeightB, nWeightA, pEvent);
    }
    return true;
}
