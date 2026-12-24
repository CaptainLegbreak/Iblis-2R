// FreeType tt_face_load_hhea (ttmtx.c): reads the 'hhea' or 'vhea' table header into the face and clears its
// metrics pointers.
struct FT_StreamRec_FT;
struct Face_14097AE70;

typedef int (*GotoTableFn_14097AE70)(Face_14097AE70* pFace, unsigned long nTag, FT_StreamRec_FT* pStream, unsigned long* pLength);

struct HoriHeader_14097AE70
{
    char pad0[0x28];
    void* long_metrics;                     // 0x28
    void* short_metrics;                    // 0x30
};

struct Face_14097AE70
{
    char pad0[0x2A0];
    GotoTableFn_14097AE70 pfnGotoTable;     // 0x2A0
};

struct FT_Frame_Field_FT;
extern const FT_Frame_Field_FT g_000000014157DD40;   // 0x000000014157DD40
struct FT_Frame_Field_FT;
typedef int FT_Error;
struct FT_StreamRec_FT;
typedef FT_StreamRec_FT* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)(FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count);
FT_Error sub_0000000140966C00(FT_Stream stream, const FT_Frame_Field_FT* fields, void* structure);   // 0x0000000140966C00

// 0x000000014097AE70
int sub_000000014097AE70(Face_14097AE70* pFace, FT_StreamRec_FT* pStream, unsigned char bVertical)
{
    int nError;
    HoriHeader_14097AE70* pHeader;

    if (bVertical)
    {
        nError = pFace->pfnGotoTable(pFace, 0x76686561, pStream, nullptr);
        if (nError)
            goto Fail;
        pHeader = (HoriHeader_14097AE70*)((char*)pFace + 0x198);
    }
    else
    {
        nError = pFace->pfnGotoTable(pFace, 0x68686561, pStream, nullptr);
        if (nError)
            goto Fail;
        pHeader = (HoriHeader_14097AE70*)((char*)pFace + 0x138);
    }

    if ((nError = sub_0000000140966C00(pStream, &g_000000014157DD40, pHeader)) != 0)
        goto Fail;

    pHeader->long_metrics = nullptr;
    pHeader->short_metrics = nullptr;

Fail:
    return nError;
}
