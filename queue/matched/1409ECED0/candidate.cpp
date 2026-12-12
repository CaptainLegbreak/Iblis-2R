struct Stream_1409ECED0;
struct Face_1409ECED0;

typedef int (*GotoTableFn_1409ECED0)(Face_1409ECED0* pFace, unsigned long nTag, Stream_1409ECED0* pStream, unsigned long* pLength);

struct Face_1409ECED0
{
    char pad0[0x100];
    char aTable[8];                      // 0x100
    char pad_rest[0x2A0 - 0x100 - 8];
    GotoTableFn_1409ECED0 pfnGotoTable;       // 0x2A0
};

extern const char g_000000014165F690[];   // 0x000000014165F690
int sub_00000001409D9810(Stream_1409ECED0* pStream, const void* pFields, void* pStructure);   // 0x00000001409D9810

// 0x00000001409ECED0
int sub_00000001409ECED0(Face_1409ECED0* pFace, Stream_1409ECED0* pStream)
{
    int nError = pFace->pfnGotoTable(pFace, 0x68656164, pStream, nullptr);
    if (nError)
        goto Exit;

    if ((nError = sub_00000001409D9810(pStream, g_000000014165F690, pFace->aTable)) != 0)
        goto Exit;

Exit:
    return nError;
}
