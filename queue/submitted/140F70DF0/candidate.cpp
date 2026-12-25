extern char g_0000000141C490F0[];   // 0x0000000141C490F0
struct Offset3_140F70DF0
{
    int aValues[3];
    Offset3_140F70DF0(int x, int y, int z) { aValues[0] = x; aValues[1] = y; aValues[2] = z; }
};
struct Region_140F70DF0
{
    const void* pType;                      // 0x00
    int nLevel;                             // 0x08
    int nLayer;                             // 0x0C
    Region_140F70DF0(int nLevelArg, int nLayerArg) : pType(g_0000000141C490F0), nLevel(nLevelArg), nLayer(nLayerArg) {}
};
struct Source_140F70DF0
{
    char pad000[0x08];
    int nLevel;                             // 0x08
};
struct Offset2_140F70DF0
{
    int nX;
    int nY;
};
void sub_0000000140F762B0(void* pContext, const Source_140F70DF0* pSource, const Region_140F70DF0* pRegion, void* pA, void* pB, void* pC, void* pD, const Offset3_140F70DF0* pOffset, int nLast);   // 0x0000000140F762B0

// Hands the flat copy on as one with a depth: layer 0 and z 0.
// 0x0000000140F70DF0
void sub_0000000140F70DF0(void* pContext, const Source_140F70DF0* pSource, void* pA, void* pB, void* pC, void* pD, const Offset2_140F70DF0* pOffset, int nLast)
{
    Offset3_140F70DF0 tOffset(pOffset->nX, pOffset->nY, 0);
    Region_140F70DF0 tRegion(pSource->nLevel, 0);
    sub_0000000140F762B0(pContext, pSource, &tRegion, pA, pB, pC, pD, &tOffset, nLast);
}
