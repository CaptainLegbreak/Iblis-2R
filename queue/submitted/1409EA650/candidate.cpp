typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef unsigned long FT_ULong;
typedef int FT_Error;

#define FT_PEEK_USHORT(p) (FT_UInt)(((FT_UInt)(p)[0] << 8) | (FT_UInt)(p)[1])
#define FT_PEEK_ULONG(p) (FT_UInt32)(((FT_UInt32)(p)[0] << 24) | ((FT_UInt32)(p)[1] << 16) | ((FT_UInt32)(p)[2] << 8) | (FT_UInt32)(p)[3])
#define FT_NEXT_USHORT(p) ((p) += 2, FT_PEEK_USHORT((p) - 2))
#define FT_NEXT_ULONG(p) ((p) += 4, FT_PEEK_ULONG((p) - 4))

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

// FreeType tt_cmap12_validate. The original rereads valid->limit and valid->level (it was built when
// ft_validator_error was not yet known to be noreturn); the volatile reads reproduce those reloads.
// 0x00000001409EA650
FT_Error sub_00000001409EA650(FT_Byte* table, TT_ValidatorRec_FT* valid)
{
    FT_Byte* p;
    FT_ULong length;
    FT_ULong num_groups;

    if (table + 16 > *(FT_Byte* volatile*)&valid->limit)
        FT_INVALID_TOO_SHORT;

    p = table + 4;
    length = FT_NEXT_ULONG(p);

    p = table + 12;
    num_groups = FT_NEXT_ULONG(p);

    if (length > (FT_ULong)(*(FT_Byte* volatile*)&valid->limit - table) ||
        length < 16 ||
        (length - 16) / 12 < num_groups)
        FT_INVALID_TOO_SHORT;

    {
        FT_ULong n, start, end, start_id, last = 0;

        for (n = 0; n < num_groups; n++)
        {
            start = FT_NEXT_ULONG(p);
            end = FT_NEXT_ULONG(p);
            start_id = FT_NEXT_ULONG(p);

            if (start > end)
                FT_INVALID_DATA;

            if (n > 0 && start <= last)
                FT_INVALID_DATA;

            if (*(volatile int*)&valid->level >= FT_VALIDATE_TIGHT)
            {
                FT_UInt32 d = end - start;

                if (d > valid->num_glyphs ||
                    start_id >= valid->num_glyphs - d)
                    FT_INVALID_GLYPH_ID;
            }

            last = end;
        }
    }

    return 0;
}
