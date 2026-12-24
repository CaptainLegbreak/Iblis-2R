typedef unsigned char FT_Byte;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef int FT_Error;
// FreeType FT_Bitmap
struct FT_Bitmap_FT
{
    unsigned int rows;                      // 0x00
    unsigned int width;                     // 0x04
    int pitch;                              // 0x08
    unsigned char* buffer;                  // 0x10
    unsigned short num_grays;               // 0x18
    unsigned char pixel_mode;               // 0x1A
    unsigned char palette_mode;             // 0x1B
    void* palette;                          // 0x20
};
// FreeType TT_SBit_MetricsRec
struct TT_SBit_MetricsRec_FT
{
    unsigned short height;                  // 0x00
    unsigned short width;                   // 0x02
    short horiBearingX;                     // 0x04
    short horiBearingY;                     // 0x06
    unsigned short horiAdvance;             // 0x08
    short vertBearingX;                     // 0x0A
    short vertBearingY;                     // 0x0C
    unsigned short vertAdvance;             // 0x0E
};
// FreeType TT_SBitDecoderRec
struct TT_SBitDecoderRec_FT
{
    void* face;                             // 0x00
    void* stream;                           // 0x08
    FT_Bitmap_FT* bitmap;                   // 0x10
    TT_SBit_MetricsRec_FT* metrics;         // 0x18
    unsigned char metrics_loaded;           // 0x20
    unsigned char bitmap_allocated;         // 0x21
    unsigned char bit_depth;                // 0x22
};

typedef TT_SBitDecoderRec_FT* TT_SBitDecoder;

// FreeType tt_sbit_decoder_load_byte_aligned
// 0x000000014097C4F0
FT_Error sub_000000014097C4F0(TT_SBitDecoder decoder, FT_Byte* p, FT_Byte* limit, FT_Int x_pos, FT_Int y_pos, FT_UInt recurse_count)
{
    FT_Error error = 0;
    FT_Byte* line;
    FT_Int pitch, width, height, line_bits, h;
    FT_UInt bit_height, bit_width;
    FT_Bitmap_FT* bitmap;

    (void)recurse_count;

    bitmap = decoder->bitmap;
    bit_width = bitmap->width;
    bit_height = bitmap->rows;
    pitch = bitmap->pitch;
    line = bitmap->buffer;

    width = decoder->metrics->width;
    height = decoder->metrics->height;

    line_bits = width * decoder->bit_depth;

    if (x_pos < 0 || (FT_UInt)(x_pos + width) > bit_width ||
        y_pos < 0 || (FT_UInt)(y_pos + height) > bit_height)
    {
        error = 3;
        goto Exit;
    }

    if (p + ((line_bits + 7) >> 3) * height > limit)
    {
        error = 3;
        goto Exit;
    }

    line += y_pos * pitch + (x_pos >> 3);
    x_pos &= 7;

    if (x_pos == 0)
    {
        for (h = height; h > 0; h--, line += pitch)
        {
            FT_Byte* pwrite = line;
            FT_Int w;

            for (w = line_bits; w >= 8; w -= 8)
            {
                pwrite[0] = (FT_Byte)(pwrite[0] | *p++);
                pwrite += 1;
            }

            if (w > 0)
                pwrite[0] = (FT_Byte)(pwrite[0] | (*p++ & (0xFF00U >> w)));
        }
    }
    else
    {
        for (h = height; h > 0; h--, line += pitch)
        {
            FT_Byte* pwrite = line;
            FT_Int w;
            FT_UInt wval = 0;

            for (w = line_bits; w >= 8; w -= 8)
            {
                wval = (FT_UInt)(wval | *p++);
                pwrite[0] = (FT_Byte)(pwrite[0] | (wval >> x_pos));
                pwrite += 1;
                wval <<= 8;
            }

            if (w > 0)
                wval = (FT_UInt)(wval | (*p++ & (0xFF00U >> w)));

            pwrite[0] = (FT_Byte)(pwrite[0] | (wval >> x_pos));

            if (x_pos + w > 8)
            {
                pwrite++;
                wval <<= 8;
                pwrite[0] = (FT_Byte)(pwrite[0] | (wval >> x_pos));
            }
        }
    }

Exit:
    return error;
}
