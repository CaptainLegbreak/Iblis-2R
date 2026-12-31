typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef unsigned long FT_ULong;
typedef int FT_Error;

#define FT_PEEK_USHORT(p) (FT_UInt)(((FT_UInt)(p)[0] << 8) | (FT_UInt)(p)[1])
#define FT_PEEK_ULONG(p) (FT_UInt32)(((FT_UInt32)(p)[0] << 24) | ((FT_UInt32)(p)[1] << 16) | ((FT_UInt32)(p)[2] << 8) | (FT_UInt32)(p)[3])
#define FT_PEEK_UOFF3(p) (FT_UInt32)(((FT_UInt32)(p)[0] << 16) | ((FT_UInt32)(p)[1] << 8) | (FT_UInt32)(p)[2])
#define FT_NEXT_USHORT(p) ((p) += 2, FT_PEEK_USHORT((p) - 2))
#define FT_NEXT_UINT24(p) ((p) += 3, FT_PEEK_UOFF3((p) - 3))
#define FT_NEXT_BYTE(p) ((FT_Byte)*(p)++)
#define FT_NEXT_ULONG(p) ((p) += 4, FT_PEEK_ULONG((p) - 4))


struct D2Object1409637B0Strc;
[[noreturn]] void sub_00000001409637B0(D2Object1409637B0Strc* pObject, int n);   // 0x00000001409637B0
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
#define FT_INVALID(e) sub_00000001409637B0((D2Object1409637B0Strc*)valid, e)
#define FT_INVALID_TOO_SHORT FT_INVALID(8)
#define FT_INVALID_DATA FT_INVALID(8)
#define FT_INVALID_GLYPH_ID FT_INVALID(0x10)
#define FT_VALIDATE_TIGHT 1
#define VALID_LIMIT (*(FT_Byte* volatile*)&valid->limit)
#define VALID_LEVEL (*(volatile int*)&valid->level)

// FreeType tt_cmap14_validate. The original rereads valid->limit and valid->level (FT_Validator is a pointer to
// volatile in FreeType); the volatile reads reproduce those reloads.
// 0x00000001409785F0
FT_Error sub_00000001409785F0(FT_Byte* table, TT_ValidatorRec_FT* valid)
{
    FT_Byte* p;
    FT_ULong length;
    FT_ULong num_selectors;

    if (table + 2 + 4 + 4 > VALID_LIMIT)
        FT_INVALID_TOO_SHORT;

    p = table + 2;
    length = FT_NEXT_ULONG(p);
    num_selectors = FT_NEXT_ULONG(p);

    if (length > (FT_ULong)(VALID_LIMIT - table) ||
        length < 10 ||
        (length - 10) / 11 < num_selectors)
        FT_INVALID_TOO_SHORT;

    // check selectors, they must be in increasing order
    {
        // we start lastVarSel at 1 because a variant selector value of 0 isn't valid
        FT_ULong n, lastVarSel = 1;

        for (n = 0; n < num_selectors; n++)
        {
            FT_ULong varSel = FT_NEXT_UINT24(p);
            FT_ULong defOff = FT_NEXT_ULONG(p);
            FT_ULong nondefOff = FT_NEXT_ULONG(p);

            if (defOff >= length || nondefOff >= length)
                FT_INVALID_TOO_SHORT;

            if (varSel < lastVarSel)
                FT_INVALID_DATA;

            lastVarSel = varSel + 1;

            // check the default table (these glyphs should be reached through the normal Unicode cmap, no GIDs, just check order)
            if (defOff != 0)
            {
                FT_Byte* defp = table + defOff;
                FT_ULong numRanges;
                FT_ULong i;
                FT_ULong lastBase = 0;

                if (defp + 4 > VALID_LIMIT)
                    FT_INVALID_TOO_SHORT;

                numRanges = FT_NEXT_ULONG(defp);

                if (numRanges > (FT_ULong)(VALID_LIMIT - defp) / 4)
                    FT_INVALID_TOO_SHORT;

                for (i = 0; i < numRanges; i++)
                {
                    FT_ULong base = FT_NEXT_UINT24(defp);
                    FT_ULong cnt = FT_NEXT_BYTE(defp);

                    if (base + cnt >= 0x110000UL)   // end of Unicode
                        FT_INVALID_DATA;

                    if (base < lastBase)
                        FT_INVALID_DATA;

                    lastBase = base + cnt + 1U;
                }
            }

            // and the non-default table (these glyphs are specified here)
            if (nondefOff != 0)
            {
                FT_Byte* ndp = table + nondefOff;
                FT_ULong numMappings;
                FT_ULong i, lastUni = 0;

                if (ndp + 4 > VALID_LIMIT)
                    FT_INVALID_TOO_SHORT;

                numMappings = FT_NEXT_ULONG(ndp);

                if (numMappings > ((FT_ULong)(VALID_LIMIT - ndp)) / 5)
                    FT_INVALID_TOO_SHORT;

                for (i = 0; i < numMappings; i++)
                {
                    FT_ULong uni = FT_NEXT_UINT24(ndp);
                    FT_ULong gid = FT_NEXT_USHORT(ndp);

                    if (uni >= 0x110000UL)          // end of Unicode
                        FT_INVALID_DATA;

                    if (uni < lastUni)
                        FT_INVALID_DATA;

                    lastUni = uni + 1U;

                    if (VALID_LEVEL >= FT_VALIDATE_TIGHT && gid >= valid->num_glyphs)
                        FT_INVALID_GLYPH_ID;
                }
            }
        }
    }

    return 0;
}
