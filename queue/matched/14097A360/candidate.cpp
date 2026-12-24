struct FT_StreamRec_FT;
struct Face_14097A360;

typedef int (*GotoTableFn_14097A360)(Face_14097A360* pFace, unsigned long nTag, FT_StreamRec_FT* pStream, unsigned long* pLength);

struct MaxProfile_14097A360
{
    long nVersion;                           // 0x00
    unsigned short nNumGlyphs;               // 0x04
    unsigned short nMaxPoints;               // 0x06
    unsigned short nMaxContours;             // 0x08
    unsigned short nMaxCompositePoints;      // 0x0A
    unsigned short nMaxCompositeContours;    // 0x0C
    unsigned short nMaxZones;                // 0x0E
    unsigned short nMaxTwilightPoints;       // 0x10
    unsigned short nMaxStorage;              // 0x12
    unsigned short nMaxFunctionDefs;         // 0x14
    unsigned short nMaxInstructionDefs;      // 0x16
    unsigned short nMaxStackElements;        // 0x18
    unsigned short nMaxSizeOfInstructions;   // 0x1A
    unsigned short nMaxComponentElements;    // 0x1C
    unsigned short nMaxComponentDepth;       // 0x1E
};

struct Face_14097A360
{
    char pad0[0x170];
    MaxProfile_14097A360 tMaxProfile;        // 0x170
    char pad_rest[0x2A0 - 0x170 - 0x20];
    GotoTableFn_14097A360 pfnGotoTable;      // 0x2A0
};

struct FT_Frame_Field_FT;
extern const FT_Frame_Field_FT g_000000014157E0F0;   // 0x000000014157E0F0
extern const FT_Frame_Field_FT g_000000014157E100;   // 0x000000014157E100
struct FT_Frame_Field_FT;
typedef int FT_Error;
struct FT_StreamRec_FT;
typedef FT_StreamRec_FT* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)(FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count);
FT_Error sub_0000000140966C00(FT_Stream stream, const FT_Frame_Field_FT* fields, void* structure);   // 0x0000000140966C00

// Loads the maximum profile table; version 1.0 adds the extra fields, with the function definitions raised to at
// least 64 and the twilight points capped to leave room for the four phantom points.
// 0x000000014097A360
int sub_000000014097A360(Face_14097A360* pFace, FT_StreamRec_FT* pStream)
{
    MaxProfile_14097A360* pMaxProfile = &pFace->tMaxProfile;

    int nError = pFace->pfnGotoTable(pFace, 0x6D617870, pStream, nullptr);
    if (nError)
        goto Exit;

    if ((nError = sub_0000000140966C00(pStream, &g_000000014157E0F0, pMaxProfile)) != 0)
        goto Exit;

    pMaxProfile->nMaxPoints = 0;
    pMaxProfile->nMaxContours = 0;
    pMaxProfile->nMaxCompositePoints = 0;
    pMaxProfile->nMaxCompositeContours = 0;
    pMaxProfile->nMaxZones = 0;
    pMaxProfile->nMaxTwilightPoints = 0;
    pMaxProfile->nMaxStorage = 0;
    pMaxProfile->nMaxFunctionDefs = 0;
    pMaxProfile->nMaxInstructionDefs = 0;
    pMaxProfile->nMaxStackElements = 0;
    pMaxProfile->nMaxSizeOfInstructions = 0;
    pMaxProfile->nMaxComponentElements = 0;
    pMaxProfile->nMaxComponentDepth = 0;

    if (pMaxProfile->nVersion >= 0x10000L)
    {
        if ((nError = sub_0000000140966C00(pStream, &g_000000014157E100, pMaxProfile)) != 0)
            goto Exit;

        if (pMaxProfile->nMaxFunctionDefs < 64)
            pMaxProfile->nMaxFunctionDefs = 64;

        if (pMaxProfile->nMaxTwilightPoints > (0xFFFFU - 4))
            pMaxProfile->nMaxTwilightPoints = 0xFFFFU - 4;
    }

Exit:
    return nError;
}
