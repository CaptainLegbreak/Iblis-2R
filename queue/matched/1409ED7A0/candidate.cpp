struct Stream_1409ED7A0;
struct Face_1409ED7A0;

typedef int (*GotoTableFn_1409ED7A0)(Face_1409ED7A0* pFace, unsigned long nTag, Stream_1409ED7A0* pStream, unsigned long* pLength);

struct Face_1409ED7A0
{
    char pad0[0x2A0];
    GotoTableFn_1409ED7A0 pfnGotoTable;       // 0x2A0
    char pad2A8[0x308 - 0x2A8];
    char aTable[8];                      // 0x308
};

extern const char g_000000014165F730[];   // 0x000000014165F730
int sub_00000001409D9810(Stream_1409ED7A0* pStream, const void* pFields, void* pStructure);   // 0x00000001409D9810

// 0x00000001409ED7A0
int sub_00000001409ED7A0(Face_1409ED7A0* pFace, Stream_1409ED7A0* pStream)
{
    int nError = pFace->pfnGotoTable(pFace, 0x50434C54, pStream, nullptr);
    if (nError)
        goto Exit;

    if ((nError = sub_00000001409D9810(pStream, g_000000014165F730, pFace->aTable)) != 0)
        goto Exit;

Exit:
    return nError;
}
