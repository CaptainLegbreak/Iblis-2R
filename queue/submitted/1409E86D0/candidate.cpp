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

// FreeType tt_cmap2_validate. The original rereads valid->limit and valid->level (it was built when
// ft_validator_error was not yet known to be noreturn); the volatile reads reproduce those reloads.
// 0x00000001409E86D0
FT_Error sub_00000001409E86D0(FT_Byte* table, TT_ValidatorRec_FT* valid)
{
    FT_Byte* p;
    FT_UInt length;

    FT_UInt n, max_subs;
    FT_Byte* keys;
    FT_Byte* subs;
    FT_Byte* glyph_ids;

    if (table + 2 + 2 > *(FT_Byte* volatile*)&valid->limit)
        FT_INVALID_TOO_SHORT;

    p = table + 2;
    length = FT_NEXT_USHORT(p);

    if (table + length > *(FT_Byte* volatile*)&valid->limit || length < 6 + 512)
        FT_INVALID_TOO_SHORT;

    keys = table + 6;

    p = keys;
    max_subs = 0;
    for (n = 0; n < 256; n++)
    {
        FT_UInt idx = FT_NEXT_USHORT(p);

        if (*(volatile int*)&valid->level >= FT_VALIDATE_PARANOID && (idx & 7) != 0)
            FT_INVALID_DATA;

        idx >>= 3;

        if (idx > max_subs)
            max_subs = idx;
    }

    subs = p;
    glyph_ids = subs + (max_subs + 1) * 8;
    if (glyph_ids > *(FT_Byte* volatile*)&valid->limit)
        FT_INVALID_TOO_SHORT;

    for (n = 0; n <= max_subs; n++)
    {
        FT_UInt first_code, code_count, offset;
        FT_Int delta;

        first_code = FT_NEXT_USHORT(p);
        code_count = FT_NEXT_USHORT(p);
        delta = FT_NEXT_SHORT(p);
        offset = FT_NEXT_USHORT(p);

        if (code_count == 0)
            continue;

        if (*(volatile int*)&valid->level >= FT_VALIDATE_PARANOID)
        {
            if (first_code >= 256 || code_count > 256 - first_code)
                FT_INVALID_DATA;
        }

        if (offset != 0)
        {
            FT_Byte* ids;

            ids = p - 2 + offset;
            if (ids < glyph_ids || ids + code_count * 2 > table + length)
                FT_INVALID_OFFSET;

            if (*(volatile int*)&valid->level >= FT_VALIDATE_TIGHT)
            {
                FT_Byte* limit = p + code_count * 2;
                FT_UInt idx;

                for (; p < limit;)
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
    }

    return 0;
}
