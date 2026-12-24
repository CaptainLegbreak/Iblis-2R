struct FT_StreamRec_FT;
struct Face_14097AB90;

typedef int (*GotoTableFn_14097AB90)(Face_14097AB90* pFace, unsigned long nTag, FT_StreamRec_FT* pStream, unsigned long* pLength);

struct Face_14097AB90
{
    char pad0[0x2A0];
    GotoTableFn_14097AB90 pfnGotoTable;       // 0x2A0
    char pad2A8[0x308 - 0x2A8];
    char aTable[8];                      // 0x308
};

struct FT_Frame_Field_FT;
extern const FT_Frame_Field_FT g_000000014157DE10;   // 0x000000014157DE10
struct FT_Frame_Field_FT;
typedef int FT_Error;
struct FT_StreamRec_FT;
typedef FT_StreamRec_FT* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)(FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count);
FT_Error sub_0000000140966C00(FT_Stream stream, const FT_Frame_Field_FT* fields, void* structure);   // 0x0000000140966C00

// 0x000000014097AB90
int sub_000000014097AB90(Face_14097AB90* pFace, FT_StreamRec_FT* pStream)
{
    int nError = pFace->pfnGotoTable(pFace, 0x50434C54, pStream, nullptr);
    if (nError)
        goto Exit;

    if ((nError = sub_0000000140966C00(pStream, &g_000000014157DE10, pFace->aTable)) != 0)
        goto Exit;

Exit:
    return nError;
}
