typedef unsigned char FT_Byte;
typedef char FT_Char;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef int FT_Error;
typedef unsigned char FT_Bool;

#define FT_BYTE_U16(p, i, s) ((unsigned short)(((const FT_Byte*)(p))[(i)]) << (s))
#define FT_PEEK_USHORT(p) ((unsigned short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_NEXT_USHORT(buffer) ((unsigned short)(buffer += 2, FT_PEEK_USHORT(buffer - 2)))
#define FT_NEXT_BYTE(buffer) ((unsigned char)*buffer++)

// FreeType TT_SBit_MetricsRec (tttypes.h)
struct TT_SBit_MetricsRec_FT
{
    FT_UShort height;                       // 0x00
    FT_UShort width;                        // 0x02
    FT_Short horiBearingX;                  // 0x04
    FT_Short horiBearingY;                  // 0x06
    FT_UShort horiAdvance;                  // 0x08
    FT_Short vertBearingX;                  // 0x0A
    FT_Short vertBearingY;                  // 0x0C
    FT_UShort vertAdvance;                  // 0x0E
};
typedef TT_SBit_MetricsRec_FT* TT_SBit_Metrics;

// FreeType FT_Bitmap (ftimage.h), rows and width
struct FT_Bitmap_FT
{
    unsigned int rows;                      // 0x00
    unsigned int width;                     // 0x04
};

// FreeType TT_SBitDecoderRec (ttsbit.c), the fields used here
struct TT_SBitDecoderRec_FT
{
    void* face;                             // 0x00
    void* stream;                           // 0x08
    FT_Bitmap_FT* bitmap;                   // 0x10
    TT_SBit_Metrics metrics;                // 0x18
};
typedef TT_SBitDecoderRec_FT* TT_SBitDecoder;

// FreeType tt_sbit_decoder_load_image (ttsbit.c)
FT_Error sub_000000014097CDB0(TT_SBitDecoder decoder, FT_UInt glyph_index, FT_Int x_pos, FT_Int y_pos, FT_UInt recurse_count, FT_Bool metrics_only);   // 0x000000014097CDB0

// FreeType tt_sbit_decoder_load_compound (ttsbit.c)
// 0x000000014097C920
FT_Error sub_000000014097C920(TT_SBitDecoder decoder, FT_Byte* p, FT_Byte* limit, FT_Int x_pos, FT_Int y_pos, FT_UInt recurse_count)
{
    FT_Error error = 0;
    FT_UInt num_components, nn;

    FT_Char horiBearingX = (FT_Char)decoder->metrics->horiBearingX;
    FT_Char horiBearingY = (FT_Char)decoder->metrics->horiBearingY;
    FT_Byte horiAdvance = (FT_Byte)decoder->metrics->horiAdvance;
    FT_Char vertBearingX = (FT_Char)decoder->metrics->vertBearingX;
    FT_Char vertBearingY = (FT_Char)decoder->metrics->vertBearingY;
    FT_Byte vertAdvance = (FT_Byte)decoder->metrics->vertAdvance;

    if (p + 2 > limit)
        goto Fail;

    num_components = FT_NEXT_USHORT(p);
    if (p + 4 * num_components > limit)
    {
        goto Fail;
    }

    for (nn = 0; nn < num_components; nn++)
    {
        FT_UInt gindex = FT_NEXT_USHORT(p);
        FT_Byte dx = FT_NEXT_BYTE(p);
        FT_Byte dy = FT_NEXT_BYTE(p);

        /* NB: a recursive call */
        error = sub_000000014097CDB0(decoder,
                                     gindex,
                                     x_pos + dx,
                                     y_pos + dy,
                                     recurse_count + 1,
                                     /* request full bitmap image */
                                     0);
        if (error)
            break;
    }

    decoder->metrics->horiBearingX = horiBearingX;
    decoder->metrics->horiBearingY = horiBearingY;
    decoder->metrics->horiAdvance = horiAdvance;
    decoder->metrics->vertBearingX = vertBearingX;
    decoder->metrics->vertBearingY = vertBearingY;
    decoder->metrics->vertAdvance = vertAdvance;
    decoder->metrics->width = (FT_Byte)decoder->bitmap->width;
    decoder->metrics->height = (FT_Byte)decoder->bitmap->rows;

Exit:
    return error;

Fail:
    error = 3; /* Invalid_File_Format */
    goto Exit;
}
