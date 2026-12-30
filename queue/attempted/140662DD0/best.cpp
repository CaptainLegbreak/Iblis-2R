struct FT_FaceRec_Kern2_FT;
struct FT_CharMapRec_FT;
struct FT_CMap_ClassRec_FT
{
    unsigned long nSize;                    // 0x00
    void* pInit;                            // 0x08
    void* pDone;                            // 0x10
    unsigned int (*pfnCharIndex)(FT_CharMapRec_FT* pMap, unsigned int nChar);   // 0x18
};
struct FT_CharMapRec_FT
{
    FT_FaceRec_Kern2_FT* pFace;             // 0x00
    int nEncoding;                          // 0x08
    unsigned short nPlatform;               // 0x0C
    unsigned short nEncodingId;             // 0x0E
    FT_CMap_ClassRec_FT* pClass;            // 0x10
};
struct FT_FaceRec_Kern2_FT
{
    long nFaces;                            // 0x00
    long nFaceIndex;                        // 0x04
    long nFaceFlags;                        // 0x08
    long nStyleFlags;                       // 0x0C
    long nGlyphs;                           // 0x10
    char a14[0x74];                         // 0x14
    FT_CharMapRec_FT* pCharMap;             // 0x88
};
typedef FT_FaceRec_Kern2_FT* FT_Face;
struct FT_Vector_FT
{
    long x;                                 // 0x00
    long y;                                 // 0x04
};
int sub_00000001409658C0(FT_Face pFace, unsigned int nLeft, unsigned int nRight, unsigned int nMode, FT_Vector_FT* pKerning);   // 0x00000001409658C0

// The glyph of a character, 0 when the face has none (FT_Get_Char_Index).
inline unsigned int GetCharIndex_140662DD0(FT_Face pFace, unsigned int nChar)
{
    unsigned int nResult = 0;
    if (pFace && pFace->pCharMap)
    {
        nResult = pFace->pCharMap->pClass->pfnCharIndex(pFace->pCharMap, nChar);
        if (nResult >= (unsigned int)pFace->nGlyphs)
            nResult = 0;
    }
    return nResult;
}

struct Glyph_140662B40
{
    int nChar;                              // 0x00
    int nSize;                              // 0x04
    int nStyle;                             // 0x08
};
#pragma pack(push, 4)
struct Box_140662B40
{
    void* p00;                              // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
    int nWidth;                             // 0x10
};
struct Entry_140662DD0
{
    unsigned short nPage;                   // 0x00
    unsigned short nWidth;                  // 0x02
    Box_140662B40 tBox;                     // 0x04
};
struct Node_140662DD0
{
    void* pNext;                            // 0x00
    Glyph_140662B40 tKey;                   // 0x08
    Entry_140662DD0 tValue;                 // 0x14
};
#pragma pack(pop)
struct Iterator_140662DD0
{
    Node_140662DD0* pNode;                  // 0x00
    unsigned long long nAt;                 // 0x08
    unsigned long long nEnd;                // 0x10
};
struct GlyphTable_141999FB0;
extern GlyphTable_141999FB0 g_0000000141999FB0;   // 0x0000000141999FB0
Iterator_140662DD0* sub_0000000140665550(Iterator_140662DD0* pOut, const Glyph_140662B40* pKey);   // 0x0000000140665550
Entry_140662DD0* sub_00000001406652F0(const Glyph_140662B40* pKey);   // 0x00000001406652F0

struct PlaceGlyph_140662B40
{
    void operator()(unsigned long long nAt, const Glyph_140662B40& tGlyph, const Box_140662B40& tBox, int nPen, int nWide) const;   // 0x0000000140662B40
};

unsigned int sub_00000001406618D0(FT_Face pFace, int nChar);   // 0x00000001406618D0
void sub_00000001406612B0(int nChar, unsigned int nGlyph, FT_Face pFace, float fScale, Entry_140662DD0* pEntry);   // 0x00000001406612B0

struct Options_140662DD0
{
    char a00[0x14];
    bool bKernSpaces;                       // 0x14
};
// What the text loop hands to each character.
struct LayoutGlyph_140662DD0
{
    FT_Face& pFace;                         // 0x00
    bool& bMissing;                         // 0x08
    float& fToPixels;                       // 0x10
    int& nSize;                             // 0x18
    int& nStyle;                            // 0x20
    float& fScale;                          // 0x28
    PlaceGlyph_140662B40& tPlace;           // 0x30
    Options_140662DD0& tOptions;            // 0x38

    int operator()(unsigned long long nAt, int nChar, bool bPlace, unsigned int* pLast) const;
};

inline bool IsSpace_140662DD0(int nChar) { return nChar == 0x20 || (nChar >= 9 && nChar <= 13); }

// Finds a character's glyph ('*' when the font has none), renders it on its first use and returns how far it moves the pen, kerning included.
// 0x0000000140662DD0
int LayoutGlyph_140662DD0::operator()(unsigned long long nAt, int nChar, bool bPlace, unsigned int* pLast) const
{
    const bool bSpace = IsSpace_140662DD0(nChar);
    unsigned int nGlyph = sub_00000001406618D0(pFace, nChar);
    int nKerning = 0;
    if (!nGlyph)
    {
        nGlyph = GetCharIndex_140662DD0(pFace, '*');
        nChar = '*';
        bMissing = true;
    }
    if ((pFace->nFaceFlags & 0x40) && pLast && *pLast)
    {
        FT_Vector_FT tKerning;
        sub_00000001409658C0(pFace, *pLast, nGlyph, 0, &tKerning);
        nKerning = (int)((float)tKerning.x * fToPixels);
    }
    {
        Glyph_140662B40 tKey = { nChar, nSize, nStyle };
        Entry_140662DD0* pEntry;
        Iterator_140662DD0 tFound;
        sub_0000000140665550(&tFound, &tKey);
        if (!tFound.pNode)
        {
            pEntry = sub_00000001406652F0(&tKey);
            sub_00000001406612B0(nChar, nGlyph, pFace, fScale, pEntry);
        }
        else
        {
            pEntry = &tFound.pNode->tValue;
            if (!pEntry->nWidth)
                sub_00000001406612B0(nChar, nGlyph, pFace, fScale, pEntry);
        }
        const Box_140662B40& tBox = pEntry->tBox;
        const int nAdvance = (int)((float)tBox.nWidth * fToPixels);
        if (bPlace)
            tPlace(nAt, tKey, tBox, nKerning, nAdvance);
        if ((!bSpace || tOptions.bKernSpaces) && pLast)
            *pLast = nGlyph;
        return nKerning + nAdvance;
    }
}
