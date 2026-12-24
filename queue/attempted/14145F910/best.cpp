int sub_000000014144F570();   // 0x000000014144F570

struct Clock_14145F910
{
    char pad00[0x10];               // 0x00
    long long nTime;                // 0x10
    char pad18[0x1e8 - 0x18];       // 0x18
};

struct Clocks_14145F910
{
    Clock_14145F910 aClocks[2];     // 0x000
    long long nPausedAt;            // 0x3D0
};

struct Owner_14145F910
{
    void* p00;                      // 0x00
    Clocks_14145F910* pClocks;      // 0x08
};

// 0x000000014145F910
// Resumes after a pause: shifts every clock by the time spent paused, clears the pause, and runs the update once more
// when the first run reports work.
void sub_000000014145F910(Owner_14145F910* pOwner, long long nNow)
{
    Clocks_14145F910* pClocks = pOwner->pClocks;
    if (pClocks->nPausedAt <= 0)
        return;
    long long nDelta = nNow - pClocks->nPausedAt;
    Clock_14145F910* pEnd = reinterpret_cast<Clock_14145F910*>(&pClocks->nPausedAt);
    for (Clock_14145F910* pClock = pClocks->aClocks; pClock != pEnd; ++pClock)
        pClock->nTime += nDelta;
    pClocks->nPausedAt = 0;
    if (sub_000000014144F570())
        sub_000000014144F570();
}
