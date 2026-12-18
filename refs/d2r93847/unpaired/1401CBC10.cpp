// Based on Iblis-Codex's OBJECT_UpdateObjectFrame (1.14d 0x004BCBB0, Source/D2Client/UNIT/Object.cpp): advances a
// client object's animation frame (doors step to their open/closed frame, the Arcane portal 0xBD and object 0x0C
// run backwards, mode 1 objects finish opening). D2R scales the step by a float rate, calls setters for the flags,
// wraps cycling animations with a modulo, and checks a door's mode with a BC_VERIFY.
struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

struct D2ObjectsTxt
{
    char _unk0x00[0x85];
    unsigned char nSelectable[8];                    // +0x85
    char _unk0x8D[0xB];
    int dwFrameCnt[8];                               // +0x98
    char _unk0xB8[0x10];
    unsigned char nCycleAnim[8];                     // +0xC8
    unsigned char nLit[8];                           // +0xD0
    char _unk0xD8[0x8];
    unsigned char nHasCollision[8];                  // +0xE0
    char _unk0xE8[0x1];
    unsigned char nStart[8];                         // +0xE9
    unsigned char nOrderFlag[8];                     // +0xF1
    char _unk0xF9[0x1];
    unsigned char nIsDoor;                           // +0xFA
    char _unk0xFB[0x29];
    unsigned char nRed;                              // +0x124
    unsigned char nGreen;                            // +0x125
    unsigned char nBlue;                             // +0x126
    char _unk0x127[0x1D];
    int dwParm7;                                     // +0x144
    char _unk0x148[0x18];
    unsigned char nOverlay;                          // +0x160
};

struct D2ObjectDataStrc
{
    D2ObjectsTxt* pObjectTxt;                        // +0x00
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    int dwUnitId;                                    // +0x08
    unsigned int dwAnimMode;                         // +0x0C
    D2ObjectDataStrc* pObjectData;                   // +0x10
    char _unk0x18[0x44];
    int nSeqCurrentFramePrecise;                     // +0x5C
    char _unk0x60[0x8];
    short nAnimationSpeed;                                // +0x68
};

void sub_000000014009B260(D2UnitStrc* pUnit);   // 0x000000014009B260
void sub_00000001401037D0(D2UnitStrc* pUnit, int nMonsterId, int nCount);   // 0x00000001401037D0
void sub_0000000140152090(D2UnitStrc* pUnit, int nArg, int nOverlay);   // 0x0000000140152090
void GFX_RefreshUnitGfx(D2UnitStrc* pUnit, int a2);   // 0x0000000140153110
void sub_00000001401CB900(D2UnitStrc* pUnit);   // 0x00000001401CB900
void sub_00000001401CC2D0(D2UnitStrc* pUnit, int nLit, unsigned char nRed, unsigned char nGreen, unsigned char nBlue);   // 0x00000001401CC2D0
void UNITS_FreeCollisionPath(D2UnitStrc* pUnit);   // 0x0000000140348B00
void sub_000000014034DF80(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DF80
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20

static __forceinline void OBJECT_StepDoorFrame(D2UnitStrc* pUnit, int nFrameCnt, float fRate)
{
    if (pUnit->dwAnimMode == 1)
    {
        const int nLastFrame = nFrameCnt - 0x100;
        if (pUnit->nSeqCurrentFramePrecise == nLastFrame)
        {
            sub_00000001401CB900(pUnit);
            return;
        }

        pUnit->nSeqCurrentFramePrecise += (int)(pUnit->nAnimationSpeed * fRate);
        if (pUnit->nSeqCurrentFramePrecise > nLastFrame)
        {
            pUnit->nSeqCurrentFramePrecise = nLastFrame;
        }
    }
    else if (pUnit->dwAnimMode == 3)
    {
        if (pUnit->nSeqCurrentFramePrecise <= 0)
        {
            sub_00000001401CB900(pUnit);
            return;
        }

        pUnit->nSeqCurrentFramePrecise -= (int)(pUnit->nAnimationSpeed * fRate);
        if (pUnit->nSeqCurrentFramePrecise < 0)
        {
            pUnit->nSeqCurrentFramePrecise = 0;
        }
    }
    else
    {
        if ([](...) -> bool
        {
#line 321 "D2Client\\src\\Unit\\Object.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Verification Failed", "BC_VERIFY: 0" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }
}

// 0x00000001401CBC10
void OBJECT_UpdateObjectFrame(D2UnitStrc* pUnit, float fRate)
{
    D2ObjectsTxt* pTxt = pUnit->pObjectData->pObjectTxt;
    unsigned int nMode = pUnit->dwAnimMode;
    const int nFrameCnt = pUnit->pObjectData->pObjectTxt->dwFrameCnt[nMode];
    if (nFrameCnt <= 0x100)
        return;

    const int nCycle = pUnit->pObjectData->pObjectTxt->nCycleAnim[nMode];
    if (!nCycle)
    {
        if (pTxt->nIsDoor)
        {
            OBJECT_StepDoorFrame(pUnit, nFrameCnt, fRate);
            return;
        }

        if (pUnit->nSeqCurrentFramePrecise >= nFrameCnt - 0x100)
        {
            if (pUnit->dwClassId == 0xBD && (nMode == 2 || nMode == 3))
            {
                const unsigned int nNewMode = nMode + 1;
                pUnit->dwAnimMode = nNewMode;
                pUnit->nSeqCurrentFramePrecise = pTxt->nStart[nNewMode] << 8;
                GFX_RefreshUnitGfx(pUnit, 0);
                sub_000000014009B260(pUnit);
                return;
            }

            if (nMode != 1)
                return;

            pUnit->dwAnimMode = 2;
            if (pTxt->nOrderFlag[2] == 1)
                sub_000000014034DF80(pUnit, 1);

            if (pTxt->dwParm7)
            {
                if (pTxt->dwParm7 == 0xFF)
                    sub_00000001401037D0(pUnit, 0x153, 4);
                else
                    sub_00000001401037D0(pUnit, 0x97, 4);
            }

            pUnit->nSeqCurrentFramePrecise = pTxt->nStart[2] << 8;
            GFX_RefreshUnitGfx(pUnit, 0);
            sub_000000014009B260(pUnit);
            if (pTxt->nOverlay)
            {
                const int nClassId = pUnit->dwClassId;
                if (nClassId == 0x162 || nClassId == 0x163 || nClassId == 0x18D || nClassId == 0x195
                    || nClassId == 0x197 || nClassId == 0x196 || nClassId == 0x164)
                    sub_0000000140152090(pUnit, 0, 0x47);
            }

            sub_000000014034EE20(pUnit, pTxt->nSelectable[pUnit->dwAnimMode]);
            sub_00000001401CC2D0(pUnit, pTxt->nLit[2], pTxt->nRed, pTxt->nGreen, pTxt->nBlue);
            if (!pTxt->nHasCollision[pUnit->dwAnimMode] && pTxt->nHasCollision[1])
                UNITS_FreeCollisionPath(pUnit);
            return;
        }
    }

    if (pUnit->dwClassId == 0x0C)
    {
        pUnit->nSeqCurrentFramePrecise -= (int)(pUnit->nAnimationSpeed * fRate);
        if (pUnit->nSeqCurrentFramePrecise < 0)
            pUnit->nSeqCurrentFramePrecise += nFrameCnt;
        return;
    }

    if (pUnit->dwClassId == 0xBD && nMode == 3)
    {
        pUnit->nSeqCurrentFramePrecise -= (int)(pUnit->nAnimationSpeed * fRate);
        if (pUnit->nSeqCurrentFramePrecise >= 0)
            return;

        pUnit->dwAnimMode = 4;
        pUnit->nSeqCurrentFramePrecise = pTxt->nStart[4] << 8;
        GFX_RefreshUnitGfx(pUnit, 0);
        sub_000000014009B260(pUnit);
        return;
    }

    pUnit->nSeqCurrentFramePrecise += (int)(pUnit->nAnimationSpeed * fRate);
    const int nFrame = pUnit->nSeqCurrentFramePrecise;
    if (nFrame >= nFrameCnt)
    {
        if (!nCycle)
            pUnit->nSeqCurrentFramePrecise = nFrameCnt - 0x100;
        else
            pUnit->nSeqCurrentFramePrecise = (pTxt->nStart[nMode] << 8) + nFrame % nFrameCnt;
    }
}
