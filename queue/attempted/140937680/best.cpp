// Runs the check at 0x140937BD0 and, in mode 1, adds the event's count weighted by its kind to two totals.
struct Event_140937680 { int unk0x00; int nCount; unsigned char pad08[0x50]; int nKind; };
struct Tracker_140937680 { unsigned char pad[0x4D9]; bool bOtherKind; unsigned char pad33A[2]; int nTotalA; int nTotalB; int nMode; };
bool sub_00000001409388F0(Tracker_140937680* pTracker, Event_140937680* pEvent);   // 0x00000001409388F0

inline void Accumulate_140937680(Tracker_140937680* pTracker, int nWeightB, int nWeightA, const Event_140937680* pEvent)
{
    pTracker->nTotalA += pEvent->nCount * nWeightA;
    pTracker->nTotalB += pEvent->nCount * nWeightB;
}

// 0x0000000140937680
bool sub_0000000140937680(Tracker_140937680* pTracker, Event_140937680* pEvent)
{
    pTracker->bOtherKind |= pEvent->nKind != 5;
    if (!sub_00000001409388F0(pTracker, pEvent))
        return false;
    if (pTracker->nMode == 1)
    {
        int nWeightB;
        int nWeightA;
        if ((1 << pEvent->nKind) & 0x2F)
        {
            nWeightB = 6;
            nWeightA = 4;
        }
        else if (pEvent->nKind - 4 == 0)
        {
            nWeightB = 12;
            nWeightA = 6;
        }
        else
        {
            nWeightA = 0;
            nWeightB = 0;
        }
        Accumulate_140937680(pTracker, nWeightB, nWeightA, pEvent);
    }
    return true;
}
