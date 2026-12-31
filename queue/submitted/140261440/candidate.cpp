#include "D2Assert.h"

struct D2UnitStrc;
struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
    bool operator==(const D2PathPointStrc& tOther) const { return X == tOther.X && Y == tOther.Y; }
    bool operator!=(const D2PathPointStrc& tOther) const { return !(*this == tOther); }
};
struct Room_140263330;
struct D2FP32_16
{
    unsigned int X;                         // 0x00
    unsigned int Y;                         // 0x04
};
// One of the last eight times the path was set: the path's state then, and the tick it held until.
struct PathRecord_140261440
{
    D2PathPointStrc tPosition;              // 0x00
    D2PathPointStrc tTarget;                // 0x04
    unsigned int nStartTick;                // 0x08
    unsigned int nEndTick;                  // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
};
struct PathHistory_140261440
{
    PathRecord_140261440 aRecords[8];       // 0x000
    int nCurrent;                           // 0x160
    bool bRecording;                        // 0x164
};
struct D2DynamicPathStrc
{
    D2FP32_16 tPrecision;                   // 0x000
    char pad008[8];
    D2PathPointStrc tTarget;                // 0x010
    char pad014[0xC];
    Room_140263330* pRoom;                  // 0x020
    char pad028[0x20];
    int dwFlags;                                // 0x048
    char pad04C[4];
    int nSkillId;                                // 0x050
    char pad054[8];
    int nMode;                  // 0x05C
    char pad060[4];
    int nVelocity;             // 0x064
    char pad068[0x38];
    int bCollisionValid;                                // 0x0A0
    int nA4;                                // 0x0A4
    int nMaxVelocity;                                // 0x0A8
    int nAC;                                // 0x0AC
    int nB0;                                // 0x0B0
    char pad0B4[0x388 - 0xB4];
    PathHistory_140261440* pHistory;        // 0x388
};
struct Settings_077F30
{
    char pad00[0xC];
    unsigned int nFrameTime;                // 0x0C
};
extern Settings_077F30* clock;   // 0x0000000141D22448

int sub_0000000140264150(Room_140263330* pRoom, int nX, int nY, int nMode, int nMask);   // 0x0000000140264150
void PATH_CalculatePath(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nArg3, int nArg4);   // 0x0000000140224420
// iblis: differs the other units call the same path and unit Path and Unit
void sub_00000001402465C0(D2UnitStrc* pUnit, float fSpeed, bool bForce, bool bAdvance);   // 0x00000001402465C0
// iblis: differs its second argument arrives in xmm1 here, a float the callee ignores

// The function's own closure, by reference.
struct CheckTick_140261440
{
    int& nRecord;                           // 0x00
    PathHistory_140261440*& pHistory;       // 0x08
    bool& bBlocked;                         // 0x10
    D2PathPointStrc& tResult;               // 0x18
    D2PathPointStrc& tLastFree;             // 0x20
    D2DynamicPathStrc*& pPath;              // 0x28
    unsigned int& nCurrentTick;             // 0x30
    unsigned int& nTick;                    // 0x38
    bool& bFirst;                           // 0x40
    D2PathPointStrc& tSavedTarget;                      // 0x48
    int& nSaved28;                          // 0x50
    D2PathPointStrc& tCurrentTarget;                         // 0x58
    D2UnitStrc*& pUnit;                     // 0x60

    __declspec(noinline) bool sub_0000000140261710(unsigned int nAtTick) const;   // 0x0000000140261710
};

inline unsigned short PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return (unsigned short)(pPath->tPrecision.X >> 16);
}
inline unsigned short PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return (unsigned short)(pPath->tPrecision.Y >> 16);
}
inline void RestorePath(D2UnitStrc* pUnit, D2DynamicPathStrc* pPath, const PathRecord_140261440* pRecord)
{
    pPath->tTarget = pRecord->tTarget;
    pPath->bCollisionValid = pRecord->n10;
    pPath->nMaxVelocity = pRecord->n14;
    pPath->nAC = pRecord->n18;
    pPath->nB0 = pRecord->n1C;
    pPath->nSkillId = pRecord->n20;
    pPath->dwFlags = pRecord->n24;
}
inline unsigned int GetCurrentTick()
{
    return clock->nFrameTime;
}

// The closure's body: steps on to the next record once its tick is reached. Returns whether the replay met the path that
// was recorded there.
// 0x0000000140261710
bool CheckTick_140261440::sub_0000000140261710(unsigned int nAtTick) const
{
    int nNext = (nRecord + 1) % 8;
    if (pHistory->aRecords[nNext].nStartTick > pHistory->aRecords[nRecord].nStartTick && nAtTick >= pHistory->aRecords[nNext].nStartTick)
    {
        nRecord = nNext;
        if (!bBlocked)
        {
            tResult = tLastFree;
            D2PathPointStrc tPosition;
            tPosition.X = PATH_GetXPosition(pPath);
            tPosition.Y = PATH_GetYPosition(pPath);
            if (tPosition.X != tLastFree.X || tPosition.Y != tLastFree.Y)
            {
                D2FP32_16 tPrecision;
                tPrecision.X = (tLastFree.X << 16) + 0x8000;
                tPrecision.Y = (tLastFree.Y << 16) + 0x8000;
                pPath->tPrecision = tPrecision;
            }
        }
        else
        {
            D2PathPointStrc tPosition;
            tPosition.X = PATH_GetXPosition(pPath);
            tPosition.Y = PATH_GetYPosition(pPath);
            tResult = tPosition;
        }
        if (bFirst)
        {
            if (pHistory->aRecords[nRecord].tTarget.X == tSavedTarget.X && pHistory->aRecords[nRecord].tTarget.Y == tSavedTarget.Y && pHistory->aRecords[nRecord].n28 == nSaved28)
                pHistory->aRecords[nRecord].tTarget = tCurrentTarget;
            bFirst = pHistory->aRecords[nRecord].tTarget.X == tCurrentTarget.X && pHistory->aRecords[nRecord].tTarget.Y == tCurrentTarget.Y;
        }
        if (tResult == pHistory->aRecords[nRecord].tPosition && !bFirst)
            return true;
        pHistory->aRecords[nRecord].tPosition = tResult;
        RestorePath(pUnit, pPath, &pHistory->aRecords[nRecord]);
        if (!bFirst)
        {
            PATH_CalculatePath(pPath, pUnit, 0, 0);
            bBlocked = true;
        }
    }
    return false;
}

// Replays a unit's path from the record that began at a tick up to now, 40 ms at a time, after a correction. Returns whether
// a step decided it; tResult is where the unit may stand.
// 0x0000000140261440
bool sub_0000000140261440(D2UnitStrc* pUnit, D2DynamicPathStrc* pPath, unsigned int nTick, bool& bBlocked, D2PathPointStrc& tResult)
{
    bool bResult = false;
    bBlocked = false;
    D2PathPointStrc tPosition;
    tPosition.X = PATH_GetXPosition(pPath);
    tPosition.Y = PATH_GetYPosition(pPath);
    D2PathPointStrc tLastFree = tPosition;
    tResult = tPosition;
    PathHistory_140261440* pHistory = pPath->pHistory;
    int nRecord = (pHistory->nCurrent + 1) % 8;
    while (nRecord != pHistory->nCurrent)
    {
        if (pHistory->aRecords[nRecord].nStartTick >= nTick)
            break;
        nRecord = (nRecord + 1) % 8;
    }
    if (pHistory->aRecords[nRecord].nStartTick != nTick)
        return true;
    int nSaved28 = pHistory->aRecords[nRecord].n28;
    D2PathPointStrc tSavedTarget = pHistory->aRecords[nRecord].tTarget;
    D2PathPointStrc tCurrentTarget = pPath->tTarget;
    pHistory->aRecords[nRecord].tTarget = tCurrentTarget;
    bool bFirst = true;
    RestorePath(pUnit, pPath, &pHistory->aRecords[nRecord]);
    pHistory->bRecording = false;
    unsigned int nCurrentTick = GetCurrentTick();
    const CheckTick_140261440 CheckTick = { nRecord, pHistory, bBlocked, tResult, tLastFree, pPath, nCurrentTick, nTick, bFirst, tSavedTarget, nSaved28, tCurrentTarget, pUnit };
    for (unsigned int nAtTick = nTick + 40; nAtTick <= nCurrentTick; nAtTick += 40)
    {
        if (!bBlocked)
        {
            D2PathPointStrc tNow;
            tNow.X = PATH_GetXPosition(pPath);
            tNow.Y = PATH_GetYPosition(pPath);
            if (!sub_0000000140264150(pPath->pRoom, tNow.X, tNow.Y, pPath->nMode, pPath->nVelocity))
                tLastFree = tNow;
        }
        if (CheckTick.sub_0000000140261710(nAtTick))
        {
            bResult = true;
            break;
        }
        if (pHistory->aRecords[nRecord].nEndTick == 0 || nAtTick <= pHistory->aRecords[nRecord].nEndTick)
            sub_00000001402465C0(pUnit, 1.0f, false, true);
    }
    pHistory->bRecording = true;
    return bResult;
}
