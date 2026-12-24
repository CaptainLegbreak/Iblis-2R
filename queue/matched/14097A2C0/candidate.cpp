struct FT_StreamRec_FT;
struct Face_14097A2C0;

typedef int (*GotoTableFn_14097A2C0)(Face_14097A2C0* pFace, unsigned long nTag, FT_StreamRec_FT* pStream, unsigned long* pLength);

struct Face_14097A2C0
{
    char pad0[0x100];
    char aTable[8];                      // 0x100
    char pad_rest[0x2A0 - 0x100 - 8];
    GotoTableFn_14097A2C0 pfnGotoTable;       // 0x2A0
};

struct FT_Frame_Field_FT;
extern const FT_Frame_Field_FT g_000000014157DD90;   // 0x000000014157DD90
struct FT_Frame_Field_FT;
typedef int FT_Error;
struct FT_StreamRec_FT;
typedef FT_StreamRec_FT* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)(FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count);
FT_Error sub_0000000140966C00(FT_Stream stream, const FT_Frame_Field_FT* fields, void* structure);   // 0x0000000140966C00

// 0x000000014097A2C0
int sub_000000014097A2C0(Face_14097A2C0* pFace, FT_StreamRec_FT* pStream)
{
    int nError = pFace->pfnGotoTable(pFace, 0x68656164, pStream, nullptr);
    if (nError)
        goto Exit;

    if ((nError = sub_0000000140966C00(pStream, &g_000000014157DD90, pFace->aTable)) != 0)
        goto Exit;

Exit:
    return nError;
}
