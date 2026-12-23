struct FT_StreamRec_FT;
struct Face_1409ED690;

typedef int (*GotoTableFn_1409ED690)(Face_1409ED690* pFace, unsigned long nTag, FT_StreamRec_FT* pStream, unsigned long* pLength);

// TT_OS2 as FreeType lays it out on Win64 (FT_ULong is 32 bits).
struct OS2_1409ED690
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

struct Face_1409ED690
{
    char pad000[0x208];
    OS2_1409ED690 os2;                      // 0x208
    char pad26E[0x2A0 - 0x208 - sizeof(OS2_1409ED690)];
    GotoTableFn_1409ED690 pfnGotoTable;     // 0x2A0
};

extern const char g_000000014165F830[];   // 0x000000014165F830
extern const char g_000000014165F818[];   // 0x000000014165F818
extern const char g_000000014165FD28[];   // 0x000000014165FD28
extern const char g_000000014165F9C8[];   // 0x000000014165F9C8
struct FT_Frame_Field_FT;
typedef int FT_Error;
struct FT_StreamRec_FT;
typedef FT_StreamRec_FT* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)(FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count);
FT_Error sub_00000001409D9810(FT_Stream stream, const FT_Frame_Field_FT* fields, void* structure);   // 0x00000001409D9810

// tt_face_load_os2: reads the OS/2 table, clearing the fields that later versions add before reading them.
// 0x00000001409ED690
int sub_00000001409ED690(Face_1409ED690* pFace, FT_StreamRec_FT* pStream)
{
    OS2_1409ED690* os2;
    int nError = pFace->pfnGotoTable(pFace, 0x4F532F32, pStream, nullptr);
    if (nError)
        goto Exit;

    os2 = &pFace->os2;
    if ((nError = sub_00000001409D9810(pStream, (const FT_Frame_Field_FT*)g_000000014165F830, os2)) != 0)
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
        if ((nError = sub_00000001409D9810(pStream, (const FT_Frame_Field_FT*)g_000000014165F818, os2)) != 0)
            goto Exit;

        if (os2->version >= 0x0002)
        {
            if ((nError = sub_00000001409D9810(pStream, (const FT_Frame_Field_FT*)g_000000014165FD28, os2)) != 0)
                goto Exit;

            if (os2->version >= 0x0005)
            {
                if ((nError = sub_00000001409D9810(pStream, (const FT_Frame_Field_FT*)g_000000014165F9C8, os2)) != 0)
                    goto Exit;
            }
        }
    }

Exit:
    return nError;
}
