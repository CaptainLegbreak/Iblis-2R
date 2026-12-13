// FreeType's find_unicode_charmap (src/base/ftobjs.c), with the FT_FaceRec and FT_CharMapRec fields it touches.

struct FT_FaceRec_;

struct FT_CharMapRec_
{
    FT_FaceRec_* face;                      // 0x00
    int encoding;                           // 0x08  FT_Encoding
    unsigned short platform_id;             // 0x0C
    unsigned short encoding_id;             // 0x0E
};
typedef FT_CharMapRec_* FT_CharMap;

struct FT_FaceRec_
{
    unsigned char pad00[0x38];
    int num_charmaps;                       // 0x38
    FT_CharMap* charmaps;                   // 0x40
    unsigned char pad48[0x88 - 0x48];
    FT_CharMap charmap;                     // 0x88
};
typedef FT_FaceRec_* FT_Face;

enum
{
    FT_ENCODING_UNICODE = 0x756E6963,       // 'unic'
    TT_PLATFORM_APPLE_UNICODE = 0,
    TT_PLATFORM_MICROSOFT = 3,
    TT_APPLE_ID_UNICODE_32 = 4,
    TT_MS_ID_UCS_4 = 10,
    FT_Err_Ok = 0,
    FT_Err_Invalid_CharMap_Handle = 0x26,
};

// Picks the face's Unicode charmap, preferring a full UCS-4 one, searching from the last charmap back.
// 0x00000001409D73D0
int sub_00000001409D73D0(FT_Face face)
{
    FT_CharMap* first;
    FT_CharMap* cur;

    first = face->charmaps;
    if (!first)
        return FT_Err_Invalid_CharMap_Handle;

    cur = first + face->num_charmaps;
    for (; --cur >= first;)
    {
        if (cur[0]->encoding == FT_ENCODING_UNICODE)
        {
            if ((cur[0]->platform_id == TT_PLATFORM_MICROSOFT && cur[0]->encoding_id == TT_MS_ID_UCS_4) ||
                (cur[0]->platform_id == TT_PLATFORM_APPLE_UNICODE && cur[0]->encoding_id == TT_APPLE_ID_UNICODE_32))
            {
                face->charmap = cur[0];
                return FT_Err_Ok;
            }
        }
    }

    cur = first + face->num_charmaps;
    for (; --cur >= first;)
    {
        if (cur[0]->encoding == FT_ENCODING_UNICODE)
        {
            face->charmap = cur[0];
            return FT_Err_Ok;
        }
    }

    return FT_Err_Invalid_CharMap_Handle;
}
