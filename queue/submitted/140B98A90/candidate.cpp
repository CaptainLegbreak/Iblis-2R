// Every 3 seconds per channel, takes a snapshot: for each of two channels that is enabled, when at least 3000 ms
// have passed since its last snapshot time, records the current time and copies the channel's live value.

struct Time_140B98A90
{
    long long nSeconds;                     // 0x00
    int nMicroseconds;                      // 0x08
    int nPad;                               // 0x0C
};

static inline long long ElapsedMs_140B98A90(Time_140B98A90 tNow, Time_140B98A90 tThen)
{
    long long nSeconds = tNow.nSeconds - tThen.nSeconds;
    if (nSeconds >= 0x20C49BA5E353F7)
        return 0x7FFFFFFFFFFFFFFF;
    if (nSeconds <= -0x20C49BA5E353F7)
        return -0x7FFFFFFFFFFFFFFF - 1;
    return nSeconds * 1000 + (tNow.nMicroseconds - tThen.nMicroseconds) / 1000;
}

struct Snapshot_140B98A90
{
    Time_140B98A90 tTime;                   // 0x00
    long long nValue;                       // 0x10
};

struct Stats_140B98A90
{
    char pad000[0x328];
    long long nEnabledB;                    // 0x328
    long long nEnabledA;                    // 0x330
    char pad338[0x818];
    long long nLiveA;                       // 0xB50
    long long nLiveB;                       // 0xB58
    char padB60[0x98];
    Snapshot_140B98A90 tSnapshotB;          // 0xBF8
    Snapshot_140B98A90 tSnapshotA;          // 0xC10
};

// __restrict: the link saw the callers and knew that the pointers do not overlap
// 0x0000000140B98A90
void sub_0000000140B98A90(Stats_140B98A90* pStats, const Time_140B98A90* __restrict pNow)
{
    if (pStats->nEnabledA > 0)
    {
        Time_140B98A90 tNow = *pNow;
        if (ElapsedMs_140B98A90(tNow, pStats->tSnapshotA.tTime) >= 3000)
        {
            pStats->tSnapshotA.nValue = pStats->nLiveA;
            pStats->tSnapshotA.tTime = tNow;
        }
    }
    if (pStats->nEnabledB > 0)
    {
        Time_140B98A90 tNow = *pNow;
        if (ElapsedMs_140B98A90(tNow, pStats->tSnapshotB.tTime) >= 3000)
        {
            pStats->tSnapshotB.nValue = pStats->nLiveB;
            pStats->tSnapshotB.tTime = tNow;
        }
    }
}
