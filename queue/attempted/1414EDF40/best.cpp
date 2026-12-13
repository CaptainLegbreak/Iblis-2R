int sub_00000001414DDBA0();   // 0x00000001414DDBA0

struct Clock_1414EDF40
{
    char pad00[0x10];               // 0x00
    long long nTime;                // 0x10
    char pad18[0x1e8 - 0x18];       // 0x18
};

struct Clocks_1414EDF40
{
    Clock_1414EDF40 aClocks[2];     // 0x000
    long long nPausedAt;            // 0x3D0
};

struct Owner_1414EDF40
{
    void* p00;                      // 0x00
    Clocks_1414EDF40* pClocks;      // 0x08
};

// 0x00000001414EDF40
// Resumes after a pause: shifts every clock by the time spent paused, clears the pause, and runs the update once more
// when the first run reports work.
void sub_00000001414EDF40(Owner_1414EDF40* pOwner, long long nNow)
{
    Clocks_1414EDF40* pClocks = pOwner->pClocks;
    if (pClocks->nPausedAt <= 0)
        return;
    long long nDelta = nNow - pClocks->nPausedAt;
    Clock_1414EDF40* pEnd = reinterpret_cast<Clock_1414EDF40*>(&pClocks->nPausedAt);
    for (Clock_1414EDF40* pClock = pClocks->aClocks; pClock != pEnd; ++pClock)
        pClock->nTime += nDelta;
    pClocks->nPausedAt = 0;
    if (sub_00000001414DDBA0())
        sub_00000001414DDBA0();
}
