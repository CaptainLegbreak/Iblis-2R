// Iblis-Codex: PATH_TraceSteps (Source/D2Common/Unknown_0064FAD0.cpp).
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
};
struct D2FP32_16
{
    unsigned int dwPrecisionX;              // 0x00
    unsigned int dwPrecisionY;              // 0x04
};
struct D2DynamicPathStrc
{
    D2FP32_16 tGameCoords;                  // 0x000
    char aPad008[0x40];
    unsigned int dwFlags;                   // 0x048
    char aPad04C[0x1B4];
    int nSavedStepsCount;                   // 0x200
    D2PathPointStrc aSavedSteps[10];        // 0x204
};

int sub_000000014028C110(D2DynamicPathStrc* pPath, D2PathPointStrc tNext, D2PathPointStrc tCurrent);   // 0x000000014028C110

// Halves a step until neither side is longer than one tile.
__forceinline void PATH_NormalizeStep(int* pX, int* pY)
{
    if (*pX >= 0)
    {
        while (*pX > 0x10000)
        {
            *pX >>= 1;
            *pY >>= 1;
        }
    }
    else
    {
        while (*pX < -0x10000)
        {
            *pX >>= 1;
            *pY >>= 1;
        }
    }
    if (*pY >= 0)
    {
        while (*pY > 0x10000)
        {
            *pX >>= 1;
            *pY >>= 1;
        }
    }
    else
    {
        while (*pY < -0x10000)
        {
            *pX >>= 1;
            *pY >>= 1;
        }
    }
}

// Follows a path's step from tile to tile until something is in the way; returns where it stopped and how many steps it took.
// 0x000000014028C420
int sub_000000014028C420(D2DynamicPathStrc* pPath, D2CoordStrc tDelta, D2FP32_16* pOutCoord, int* pSteps)
{
    pPath->nSavedStepsCount = 0;
    D2CoordStrc tStep;
    tStep = tDelta;
    PATH_NormalizeStep(&tStep.nX, &tStep.nY);

    D2FP32_16 tCoord = pPath->tGameCoords;
    D2PathPointStrc tCurrent;
    tCurrent.X = tCoord.dwPrecisionX >> 16;
    tCurrent.Y = tCoord.dwPrecisionY >> 16;
    D2FP32_16 tEndCoord;
    tEndCoord.dwPrecisionX = tCoord.dwPrecisionX + tDelta.nX;
    tEndCoord.dwPrecisionY = tCoord.dwPrecisionY + tDelta.nY;
    D2PathPointStrc tEnd;
    tEnd.X = tEndCoord.dwPrecisionX >> 16;
    tEnd.Y = tEndCoord.dwPrecisionY >> 16;
    const unsigned int bSaveSteps = pPath->dwFlags & 0x20000;
    while (tCurrent.X != tEnd.X || tCurrent.Y != tEnd.Y)
    {
        D2FP32_16 tNextCoord;
        tNextCoord.dwPrecisionX = tCoord.dwPrecisionX + tStep.nX;
        tNextCoord.dwPrecisionY = tCoord.dwPrecisionY + tStep.nY;
        D2PathPointStrc tNext;
        tNext.X = tNextCoord.dwPrecisionX >> 16;
        tNext.Y = tNextCoord.dwPrecisionY >> 16;
        if (tCurrent.X != tNext.X || tCurrent.Y != tNext.Y)
        {
            if (!sub_000000014028C110(pPath, tNext, tCurrent))
            {
                const unsigned int dwX = (tCoord.dwPrecisionX & 0xFFFF0000) + 0x8000;
                const int nTaken = pPath->nSavedStepsCount;
                const unsigned int dwY = (tCoord.dwPrecisionY & 0xFFFF0000) + 0x8000;
                pOutCoord->dwPrecisionX = dwX;
                pOutCoord->dwPrecisionY = dwY;
                *pSteps = nTaken;
                return 1;
            }
            if (bSaveSteps)
                pPath->aSavedSteps[pPath->nSavedStepsCount] = tNext;
            ++pPath->nSavedStepsCount;
            if (pPath->nSavedStepsCount >= 10)
                break;
        }
        tCoord = tNextCoord;
        tCurrent = tNext;
    }
    const int nSteps = pPath->nSavedStepsCount;
    if (nSteps)
        pPath->dwFlags |= 8;
    *pOutCoord = tEndCoord;
    *pSteps = nSteps;
    return 0;
}
