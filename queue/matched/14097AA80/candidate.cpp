struct FT_StreamRec_FT;
struct Face_14097AA80;

typedef int (*GotoTableFn_14097AA80)(Face_14097AA80* pFace, unsigned long nTag, FT_StreamRec_FT* pStream, unsigned long* pLength);

// TT_OS2 as FreeType lays it out on Win64 (FT_ULong is 32 bits).
struct OS2_14097AA80
{
    unsigned short version;                 // 0x00
    char pad02[0x4E];
    unsigned long ulCodePageRange1;         // 0x50
    unsigned long ulCodePageRange2;         // 0x54
    short sxHeight;                         // 0x58
    short sCapHeight;                       // 0x5A
    unsigned short usDefaultChar;           // 0x5C
    unsigned short usBreakChar;             // 0x5E
    unsigned short usMaxContext;            // 0x60
    unsigned short usLowerOpticalPointSize; // 0x62
    unsigned short usUpperOpticalPointSize; // 0x64
};

struct Face_14097AA80
{
    char pad000[0x208];
    OS2_14097AA80 os2;                      // 0x208
    char pad26E[0x2A0 - 0x208 - sizeof(OS2_14097AA80)];
    GotoTableFn_14097AA80 pfnGotoTable;     // 0x2A0
};

struct FT_Frame_Field_FT;
extern const FT_Frame_Field_FT g_000000014157E040;   // 0x000000014157E040
extern const FT_Frame_Field_FT g_000000014157DEC8;   // 0x000000014157DEC8
extern const FT_Frame_Field_FT g_000000014157D9E8;   // 0x000000014157D9E8
extern const FT_Frame_Field_FT g_000000014157DF78;   // 0x000000014157DF78
struct FT_Frame_Field_FT;
typedef int FT_Error;
struct FT_StreamRec_FT;
typedef FT_StreamRec_FT* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)(FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count);
FT_Error sub_0000000140966C00(FT_Stream stream, const FT_Frame_Field_FT* fields, void* structure);   // 0x0000000140966C00

// tt_face_load_os2: reads the OS/2 table, clearing the fields that later versions add before reading them.
// 0x000000014097AA80
int sub_000000014097AA80(Face_14097AA80* pFace, FT_StreamRec_FT* pStream)
{
    OS2_14097AA80* os2;
    int nError = pFace->pfnGotoTable(pFace, 0x4F532F32, pStream, nullptr);
    if (nError)
        goto Exit;

    os2 = &pFace->os2;
    if ((nError = sub_0000000140966C00(pStream, &g_000000014157E040, os2)) != 0)
        goto Exit;

    os2->ulCodePageRange1 = 0;
    os2->ulCodePageRange2 = 0;
    os2->sxHeight = 0;
    os2->sCapHeight = 0;
    os2->usDefaultChar = 0;
    os2->usBreakChar = 0;
    os2->usMaxContext = 0;
    os2->usLowerOpticalPointSize = 0;
    os2->usUpperOpticalPointSize = 0xFFFF;

    if (os2->version >= 0x0001)
    {
        if ((nError = sub_0000000140966C00(pStream, &g_000000014157DEC8, os2)) != 0)
            goto Exit;

        if (os2->version >= 0x0002)
        {
            if ((nError = sub_0000000140966C00(pStream, &g_000000014157D9E8, os2)) != 0)
                goto Exit;

            if (os2->version >= 0x0005)
            {
                if ((nError = sub_0000000140966C00(pStream, &g_000000014157DF78, os2)) != 0)
                    goto Exit;
            }
        }
    }

Exit:
    return nError;
}
