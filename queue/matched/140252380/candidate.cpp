extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct CycleStep_140252040
{
    int nAngle;                             // 0x00
    int n04;                                // 0x04
    unsigned char nRed;                     // 0x08
    unsigned char nGreen;                   // 0x09
    unsigned char nBlue;                    // 0x0A
    unsigned char n0B;                      // 0x0B
};
extern CycleStep_140252040 g_00000001418FF9B0[];   // 0x00000001418FF9B0
extern CycleStep_140252040 g_00000001418FFA10[];   // 0x00000001418FFA10
extern CycleStep_140252040 g_00000001418FFA60[];   // 0x00000001418FFA60

struct Environment_140252040
{
    int nStep;                              // 0x00
    int n04;                                // 0x04
    float fTime;                            // 0x08
    char pad0C[0x20];
    int nUnitsPerDegree;                    // 0x2C
    char pad30[4];
    int bEclipse;                           // 0x34
};

// Advances the time of day by a frame's time (faster in act 4 and at night in act 3); wraps at a full day, and moves
// on to the next step of the cycle once its start has passed.
// 0x0000000140252380
void sub_0000000140252380(Environment_140252040* pEnv, int nAct, float fDelta)
{
    pEnv->fTime += fDelta;
    if (!pEnv->bEclipse)
    {
        if (nAct == 3)
            pEnv->fTime += fDelta * 15.0f;
        else if (g_00000001418FFA10[pEnv->nStep].n04 == 2)
        {
            pEnv->fTime += fDelta;
            if (nAct == 2)
                pEnv->fTime += fDelta * 8.0f;
        }
    }
    int nUnits = pEnv->nUnitsPerDegree;
    if (pEnv->fTime >= (float)(nUnits * 360))
        pEnv->fTime = 0;

    int nNextStep = pEnv->nStep + 1;
    int nStep = pEnv->nStep;
    int nNext = (unsigned int)nNextStep < 6 ? nNextStep : 0;
    CycleStep_140252040* pStep;
    CycleStep_140252040* pNext;
    if (!pEnv->bEclipse)
    {
        pStep = &g_00000001418FFA10[nStep];
        pNext = &g_00000001418FFA10[nNext];
    }
    else if (nAct == 3)
    {
        pStep = &g_00000001418FF9B0[nStep];
        pNext = &g_00000001418FF9B0[nNext];
    }
    else
    {
        pStep = &g_00000001418FFA60[nStep];
        pNext = &g_00000001418FFA60[nNext];
    }

    int nStart = pStep->nAngle;
    float fElapsed;
    if (pEnv->fTime >= (float)(nStart * nUnits))
        fElapsed = pEnv->fTime - (float)(nStart * nUnits);
    else
        fElapsed = (float)((360 - nStart) * nUnits) + pEnv->fTime;
    // non-original: the original has something here that keeps the compiler from moving memory accesses across.
    _ReadWriteBarrier();
    int nEnd = pNext->nAngle;
    int nSpan = nStart <= nEnd ? nEnd - nStart : nEnd - nStart + 360;
    if (fElapsed > (float)(nSpan * nUnits))
    {
        pEnv->nStep = nNextStep;
        if ((unsigned int)pEnv->nStep >= 6)
            pEnv->nStep = 0;
        CycleStep_140252040* pNew = !pEnv->bEclipse ? &g_00000001418FFA10[pEnv->nStep] : &g_00000001418FFA60[pEnv->nStep];
        pEnv->n04 = pNew->n04;
        pEnv->fTime = (float)(nUnits * pNew->nAngle);
    }
}
