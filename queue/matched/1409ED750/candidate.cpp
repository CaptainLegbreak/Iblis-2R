struct Stream_1409ED750;
struct Face_1409ED750;

typedef int (*GotoTableFn_1409ED750)(Face_1409ED750* pFace, unsigned long nTag, Stream_1409ED750* pStream, unsigned long* pLength);

struct Face_1409ED750
{
    char pad0[0x270];
    char aTable[8];                      // 0x270
    char pad_rest[0x2A0 - 0x270 - 8];
    GotoTableFn_1409ED750 pfnGotoTable;       // 0x2A0
};

extern const char g_000000014165F778[];   // 0x000000014165F778
int sub_00000001409D9810(Stream_1409ED750* pStream, const void* pFields, void* pStructure);   // 0x00000001409D9810

// 0x00000001409ED750
int sub_00000001409ED750(Face_1409ED750* pFace, Stream_1409ED750* pStream)
{
    int nError = pFace->pfnGotoTable(pFace, 0x706F7374, pStream, nullptr);
    if (nError)
        goto Exit;

    if ((nError = sub_00000001409D9810(pStream, g_000000014165F778, pFace->aTable)) != 0)
        goto Exit;

Exit:
    return nError;
}
