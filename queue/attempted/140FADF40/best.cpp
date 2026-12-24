// iblis: fp:fast
struct IntVector_140FADF40
{
    int nX;
    int nY;
    int nZ;
    IntVector_140FADF40() : nX(0), nY(0), nZ(0) {}
    IntVector_140FADF40(int x, int y, int z) : nX(x), nY(y), nZ(z) {}
    void Set(int x, int y, int z) { nX = x; nY = y; nZ = z; }
};
struct Object_140FADF40
{
    char pad00[0x08];
    IntVector_140FADF40 tVector;            // 0x08
    IntVector_140FADF40 tScaled;            // 0x14
    float fScale;                           // 0x20
    int nKeep;                              // 0x24
    char pad28[0x60 - 0x28];
    int nHandle;                            // 0x60
};
void sub_0000000140FAEAC0(Object_140FADF40* pThis, int nHandle);   // 0x0000000140FAEAC0

// Releases the pending handle, then works out the vector divided by the scale; with no scale both are cleared
// (the vector only when it is not kept).
// 0x0000000140FADF40
void sub_0000000140FADF40(Object_140FADF40* pThis)
{
    if (pThis->nHandle)
    {
        sub_0000000140FAEAC0(pThis, pThis->nHandle);
        pThis->nHandle = 0;
    }
    if (pThis->fScale != 0.0f)
    {
        float fInverse = 1.0f / pThis->fScale;
        IntVector_140FADF40 tResult((int)((float)pThis->tVector.nX * fInverse), (int)((float)pThis->tVector.nY * fInverse), (int)((float)pThis->tVector.nZ * fInverse));
        pThis->tScaled.nX = tResult.nX;
        pThis->tScaled.nY = tResult.nY;
        pThis->tScaled.nZ = tResult.nZ;
    }
    else
    {
        pThis->tScaled = IntVector_140FADF40();
        if (!pThis->nKeep)
            pThis->tVector = IntVector_140FADF40();
    }
}
