// FreeType tt_face_load_hhea (ttmtx.c): reads the 'hhea' or 'vhea' table header into the face and clears its
// metrics pointers.
struct FT_StreamRec_FT;
struct Face_1409EDA80;

typedef int (*GotoTableFn_1409EDA80)(Face_1409EDA80* pFace, unsigned long nTag, FT_StreamRec_FT* pStream, unsigned long* pLength);

struct HoriHeader_1409EDA80
{
    char pad0[0x28];
    void* long_metrics;                     // 0x28
    void* short_metrics;                    // 0x30
};

struct Face_1409EDA80
{
    char pad0[0x2A0];
    GotoTableFn_1409EDA80 pfnGotoTable;     // 0x2A0
};

struct FT_Frame_Field_FT;
extern const FT_Frame_Field_FT g_00000001416600B0;   // 0x00000001416600B0
struct FT_Frame_Field_FT;
typedef int FT_Error;
struct FT_StreamRec_FT;
typedef FT_StreamRec_FT* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)(FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count);
FT_Error sub_00000001409D9810(FT_Stream stream, const FT_Frame_Field_FT* fields, void* structure);   // 0x00000001409D9810

// 0x00000001409EDA80
int sub_00000001409EDA80(Face_1409EDA80* pFace, FT_StreamRec_FT* pStream, unsigned char bVertical)
{
    int nError;
    HoriHeader_1409EDA80* pHeader;

    if (bVertical)
    {
        nError = pFace->pfnGotoTable(pFace, 0x76686561, pStream, nullptr);
        if (nError)
            goto Fail;
        pHeader = (HoriHeader_1409EDA80*)((char*)pFace + 0x198);
    }
    else
    {
        nError = pFace->pfnGotoTable(pFace, 0x68686561, pStream, nullptr);
        if (nError)
            goto Fail;
        pHeader = (HoriHeader_1409EDA80*)((char*)pFace + 0x138);
    }

    if ((nError = sub_00000001409D9810(pStream, &g_00000001416600B0, pHeader)) != 0)
        goto Fail;

    pHeader->long_metrics = nullptr;
    pHeader->short_metrics = nullptr;

Fail:
    return nError;
}
