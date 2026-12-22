// iblis: fp:fast
struct IntVector_141032210
{
    int nX;
    int nY;
    int nZ;
    IntVector_141032210() : nX(0), nY(0), nZ(0) {}
    IntVector_141032210(int x, int y, int z) : nX(x), nY(y), nZ(z) {}
    void Set(int x, int y, int z) { nX = x; nY = y; nZ = z; }
};
struct Object_141032210
{
    char pad00[0x08];
    IntVector_141032210 tVector;            // 0x08
    IntVector_141032210 tScaled;            // 0x14
    float fScale;                           // 0x20
    int nKeep;                              // 0x24
    char pad28[0x60 - 0x28];
    int nHandle;                            // 0x60
};
void sub_0000000141032D90(Object_141032210* pThis, int nHandle);   // 0x0000000141032D90

// Releases the pending handle, then works out the vector divided by the scale; with no scale both are cleared
// (the vector only when it is not kept).
// 0x0000000141032210
void sub_0000000141032210(Object_141032210* pThis)
{
    if (pThis->nHandle)
    {
        sub_0000000141032D90(pThis, pThis->nHandle);
        pThis->nHandle = 0;
    }
    if (pThis->fScale != 0.0f)
    {
        float fInverse = 1.0f / pThis->fScale;
        IntVector_141032210 tResult((int)((float)pThis->tVector.nX * fInverse), (int)((float)pThis->tVector.nY * fInverse), (int)((float)pThis->tVector.nZ * fInverse));
        pThis->tScaled.nX = tResult.nX;
        pThis->tScaled.nY = tResult.nY;
        pThis->tScaled.nZ = tResult.nZ;
    }
    else
    {
        pThis->tScaled = IntVector_141032210();
        if (!pThis->nKeep)
            pThis->tVector = IntVector_141032210();
    }
}
