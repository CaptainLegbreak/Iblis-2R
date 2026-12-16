typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef unsigned long FT_ULong;
typedef int FT_Error;

#define FT_BYTE_(p, i) (((const FT_Byte*)(p))[(i)])
#define FT_BYTE_U16(p, i, s) ((unsigned short)(FT_BYTE_(p, i)) << (s))
#define FT_BYTE_U32(p, i, s) ((FT_UInt32)(FT_BYTE_(p, i)) << (s))
#define FT_PEEK_SHORT(p) ((short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_PEEK_USHORT(p) ((unsigned short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_PEEK_ULONG(p) ((FT_UInt32)(FT_BYTE_U32(p, 0, 24) | FT_BYTE_U32(p, 1, 16) | FT_BYTE_U32(p, 2, 8) | FT_BYTE_U32(p, 3, 0)))
#define FT_NEXT_SHORT(buffer) ((short)(buffer += 2, FT_PEEK_SHORT(buffer - 2)))
#define FT_NEXT_USHORT(buffer) ((unsigned short)(buffer += 2, FT_PEEK_USHORT(buffer - 2)))
#define FT_NEXT_ULONG(buffer) ((unsigned long)(buffer += 4, FT_PEEK_ULONG(buffer - 4)))


struct D2Object1409D63C0Strc;
[[noreturn]] void sub_00000001409D63C0(D2Object1409D63C0Strc* pObject, int n);   // 0x00000001409D63C0
// iblis: differs ft_validator_error longjmps out, so it never returns; the original's int3 after each call shows the compiler knew that

// FreeType TT_ValidatorRec: FT_ValidatorRec (jmp_buf, base, limit, level, error) then num_glyphs
struct TT_ValidatorRec_FT
{
    char jump_buffer[0x100];                // 0x000
    FT_Byte* base;                          // 0x100
    FT_Byte* limit;                         // 0x108
    int level;                              // 0x110
    FT_Error error;                         // 0x114
    char unk0x118[8];
    FT_UInt num_glyphs;                     // 0x120
};
#define FT_INVALID(e) sub_00000001409D63C0((D2Object1409D63C0Strc*)valid, e)
#define FT_INVALID_TOO_SHORT FT_INVALID(8)
#define FT_INVALID_DATA FT_INVALID(8)
#define FT_INVALID_GLYPH_ID FT_INVALID(0x10)
#define FT_VALIDATE_TIGHT 1
typedef int FT_Int;
#define FT_INVALID_OFFSET FT_INVALID(9)
#define FT_VALIDATE_PARANOID 2

#define LIMIT (*(FT_Byte* volatile*)&valid->limit)
#define LEVEL (*(volatile int*)&valid->level)

// FreeType tt_cmap4_validate. The original rereads valid->limit and valid->level (it was built when
// ft_validator_error was not yet known to be noreturn); the volatile reads (LIMIT, LEVEL) reproduce those reloads.
// 0x00000001409E8E60
FT_Error sub_00000001409E8E60(FT_Byte* table, TT_ValidatorRec_FT* valid)
{
    FT_Byte* p;
    FT_UInt length;

    FT_Byte *ends, *starts, *offsets, *deltas, *glyph_ids;
    FT_UInt num_segs;
    FT_Error error = 0;

    if (table + 2 + 2 > LIMIT)
        FT_INVALID_TOO_SHORT;

    p = table + 2;
    length = FT_NEXT_USHORT(p);

    if (table + length > LIMIT)
    {
        if (LEVEL >= FT_VALIDATE_TIGHT)
            FT_INVALID_TOO_SHORT;

        length = (FT_UInt)(LIMIT - table);
    }

    if (length < 16)
        FT_INVALID_TOO_SHORT;

    p = table + 6;
    num_segs = FT_NEXT_USHORT(p);

    if (LEVEL >= FT_VALIDATE_PARANOID)
    {
        if (num_segs & 1)
            FT_INVALID_DATA;
    }

    num_segs /= 2;

    if (length < 16 + num_segs * 2 * 4)
        FT_INVALID_TOO_SHORT;

    if (LEVEL >= FT_VALIDATE_PARANOID)
    {
        FT_UInt search_range = FT_NEXT_USHORT(p);
        FT_UInt entry_selector = FT_NEXT_USHORT(p);
        FT_UInt range_shift = FT_NEXT_USHORT(p);

        if ((search_range | range_shift) & 1)
            FT_INVALID_DATA;

        search_range /= 2;
        range_shift /= 2;

        if (search_range > num_segs ||
            search_range * 2 < num_segs ||
            search_range + range_shift != num_segs ||
            search_range != (1U << entry_selector))
            FT_INVALID_DATA;
    }

    ends = table + 14;
    starts = table + 16 + num_segs * 2;
    deltas = starts + num_segs * 2;
    offsets = deltas + num_segs * 2;
    glyph_ids = offsets + num_segs * 2;

    if (LEVEL >= FT_VALIDATE_PARANOID)
    {
        p = ends + (num_segs - 1) * 2;
        if (FT_PEEK_USHORT(p) != 0xFFFFU)
            FT_INVALID_DATA;
    }

    {
        FT_UInt start, end, offset, n;
        FT_UInt last_start = 0, last_end = 0;
        FT_Int delta;
        FT_Byte* p_start = starts;
        FT_Byte* p_end = ends;
        FT_Byte* p_delta = deltas;
        FT_Byte* p_offset = offsets;

        for (n = 0; n < num_segs; n++)
        {
            p = p_offset;
            start = FT_NEXT_USHORT(p_start);
            end = FT_NEXT_USHORT(p_end);
            delta = FT_NEXT_SHORT(p_delta);
            offset = FT_NEXT_USHORT(p_offset);

            if (start > end)
                FT_INVALID_DATA;

            if (start <= last_end && n > 0)
            {
                if (LEVEL >= FT_VALIDATE_TIGHT)
                    FT_INVALID_DATA;
                else
                {
                    if (last_start > start || last_end > end)
                        error |= 1;
                    else
                        error |= 2;
                }
            }

            if (offset && offset != 0xFFFFU)
            {
                p += offset;

                if (LEVEL >= FT_VALIDATE_TIGHT)
                {
                    if (p < glyph_ids ||
                        p + (end - start + 1) * 2 > table + length)
                        FT_INVALID_DATA;
                }
                else if (n != num_segs - 1 ||
                         !(start == 0xFFFFU && end == 0xFFFFU))
                {
                    if (p < glyph_ids ||
                        p + (end - start + 1) * 2 > LIMIT)
                        FT_INVALID_DATA;
                }

                if (LEVEL >= FT_VALIDATE_TIGHT)
                {
                    FT_UInt i, idx;

                    for (i = start; i < end; i++)
                    {
                        idx = FT_NEXT_USHORT(p);
                        if (idx != 0)
                        {
                            idx = (FT_UInt)((FT_Int)idx + delta) & 0xFFFFU;

                            if (idx >= valid->num_glyphs)
                                FT_INVALID_GLYPH_ID;
                        }
                    }
                }
            }
            else if (offset == 0xFFFFU)
            {
                if (LEVEL >= FT_VALIDATE_PARANOID ||
                    n != num_segs - 1 ||
                    !(start == 0xFFFFU && end == 0xFFFFU))
                    FT_INVALID_DATA;
            }

            last_start = start;
            last_end = end;
        }
    }

    return error;
}
