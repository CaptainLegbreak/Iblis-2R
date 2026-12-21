typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef long FT_Fixed;

// FreeType TT_FaceRec (only the tables get_sfnt_table hands out)
struct TT_FaceRec_FT
{
    FT_Byte pad_0[0x100];
    FT_Byte header[0x38];                   // 0x100 TT_Header
    FT_Byte horizontal[0x38];               // 0x138 TT_HoriHeader
    FT_Byte max_profile[0x20];              // 0x170 TT_MaxProfile
    FT_Bool vertical_info;                  // 0x190
    FT_Byte pad_191[0x7];
    FT_Byte vertical[0x70];                 // 0x198 TT_VertHeader
    struct
    {
        FT_UShort version;                  // 0x208
        FT_Byte rest[0x66];
    } os2;                                  // 0x208 TT_OS2
    FT_Byte postscript[0x98];               // 0x270 TT_Postscript
    struct
    {
        FT_Fixed Version;                   // 0x308
        FT_Byte rest[0x34];
    } pclt;                                 // 0x308 TT_PCLT
};
typedef TT_FaceRec_FT* TT_Face;
typedef int FT_Sfnt_Tag;

// FreeType get_sfnt_table (sfdriver.c)
// 0x00000001409E4870
void* sub_00000001409E4870(TT_Face face, FT_Sfnt_Tag tag)
{
    void* table;

    switch (tag)
    {
    case 0: /* FT_SFNT_HEAD */
        table = &face->header;
        break;

    case 3: /* FT_SFNT_HHEA */
        table = &face->horizontal;
        break;

    case 4: /* FT_SFNT_VHEA */
        table = face->vertical_info ? &face->vertical : 0;
        break;

    case 2: /* FT_SFNT_OS2 */
        table = (face->os2.version == 0xFFFFU) ? 0 : &face->os2;
        break;

    case 5: /* FT_SFNT_POST */
        table = &face->postscript;
        break;

    case 1: /* FT_SFNT_MAXP */
        table = &face->max_profile;
        break;

    case 6: /* FT_SFNT_PCLT */
        table = face->pclt.Version ? &face->pclt : 0;
        break;

    default:
        table = 0;
    }

    return table;
}
