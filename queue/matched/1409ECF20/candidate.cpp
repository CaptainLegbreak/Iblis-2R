struct FT_StreamRec_FT;
struct Face_1409ECF20;

typedef int (*GotoTableFn_1409ECF20)(Face_1409ECF20* pFace, unsigned long nTag, FT_StreamRec_FT* pStream, unsigned long* pLength);

struct Face_1409ECF20
{
    char pad0[0x100];
    char aTable[8];                      // 0x100
    char pad_rest[0x2A0 - 0x100 - 8];
    GotoTableFn_1409ECF20 pfnGotoTable;       // 0x2A0
};

struct FT_Frame_Field_FT;
extern const FT_Frame_Field_FT g_000000014165F690;   // 0x000000014165F690
struct FT_Frame_Field_FT;
typedef int FT_Error;
struct FT_StreamRec_FT;
typedef FT_StreamRec_FT* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)(FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count);
FT_Error sub_00000001409D9810(FT_Stream stream, const FT_Frame_Field_FT* fields, void* structure);   // 0x00000001409D9810

// 0x00000001409ECF20
int sub_00000001409ECF20(Face_1409ECF20* pFace, FT_StreamRec_FT* pStream)
{
    int nError = pFace->pfnGotoTable(pFace, 0x62686564, pStream, nullptr);
    if (nError)
        goto Exit;

    if ((nError = sub_00000001409D9810(pStream, &g_000000014165F690, pFace->aTable)) != 0)
        goto Exit;

Exit:
    return nError;
}
