typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/ftalloc.h"
#include "/home/claude/scripts/ft/cffindex.h"

FT_Error sub_00000001409D9670(FT_Stream stream, FT_ULong pos, FT_Byte* buffer, FT_ULong count);   // 0x00000001409D9670
// iblis: differs FreeType FT_Stream_ReadAt; this unit names the stream record FT_StreamRec_FT
FT_Error sub_00000001409D96F0(FT_Stream stream, FT_ULong count);   // 0x00000001409D96F0
// iblis: differs FreeType FT_Stream_EnterFrame; this unit names the stream record FT_StreamRec_FT
#include "/home/claude/scripts/ft/ftstream_inl.h"

#define FT_BYTE_U16(p, i, s) ((unsigned short)(((const FT_Byte*)(p))[(i)]) << (s))
#define FT_BYTE_U32(p, i, s) ((FT_UInt32)(((const FT_Byte*)(p))[(i)]) << (s))
#define FT_PEEK_USHORT(p) ((unsigned short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_PEEK_ULONG(p) ((FT_UInt32)(FT_BYTE_U32(p, 0, 24) | FT_BYTE_U32(p, 1, 16) | FT_BYTE_U32(p, 2, 8) | FT_BYTE_U32(p, 3, 0)))
#define FT_NEXT_USHORT(buffer) ((unsigned short)(buffer += 2, FT_PEEK_USHORT(buffer - 2)))
#define FT_NEXT_ULONG(buffer) ((unsigned long)(buffer += 4, FT_PEEK_ULONG(buffer - 4)))

struct TT_FaceRec_FT;
typedef TT_FaceRec_FT* TT_Face;
typedef FT_Error (*TT_Loader_GotoTableFunc)(TT_Face face, FT_ULong tag, FT_Stream stream, FT_ULong* length);

// FreeType TT_FaceRec, the fields used here
struct TT_FaceRec_FT
{
    FT_Byte pad_0[0x2A0];
    TT_Loader_GotoTableFunc goto_table;     // 0x2A0
    FT_Byte pad_2A8[0x440 - 0x2A8];
    FT_Byte* kern_table;                    // 0x440
    FT_ULong kern_table_size;               // 0x448
    FT_UInt num_kern_tables;                // 0x44C
    FT_UInt32 kern_avail_bits;              // 0x450
    FT_UInt32 kern_order_bits;              // 0x454
};

#define TTAG_kern 0x6B65726EUL

// FreeType tt_face_load_kern (ttkern.c)
// 0x00000001409EC340
FT_Error sub_00000001409EC340(TT_Face face, FT_Stream stream)
{
    FT_Error error;
    FT_ULong table_size;
    FT_Byte* p;
    FT_Byte* p_limit;
    FT_UInt nn, num_tables;
    FT_UInt32 avail = 0, ordered = 0;

    /* the kern table is optional; exit silently if it is missing */
    error = face->goto_table(face, TTAG_kern, stream, &table_size);
    if (error)
        goto Exit;

    if (table_size < 4) /* the case of a malformed table */
    {
        error = 0x8E; /* Table_Missing */
        goto Exit;
    }

    if (FT_FRAME_EXTRACT(table_size, face->kern_table))
    {
        goto Exit;
    }

    face->kern_table_size = table_size;

    p = face->kern_table;
    p_limit = p + table_size;

    p += 2; /* skip version */
    num_tables = FT_NEXT_USHORT(p);

    if (num_tables > 32) /* we only support up to 32 sub-tables */
        num_tables = 32;

    for (nn = 0; nn < num_tables; nn++)
    {
        FT_UInt num_pairs, length, coverage, format;
        FT_Byte* p_next;
        FT_UInt32 mask = (FT_UInt32)1UL << nn;

        if (p + 6 > p_limit)
            break;

        p_next = p;

        p += 2; /* skip version */
        length = FT_NEXT_USHORT(p);
        coverage = FT_NEXT_USHORT(p);

        if (length <= 6 + 8)
            break;

        p_next += length;

        if (p_next > p_limit) /* handle broken table */
            p_next = p_limit;

        format = coverage >> 8;

        /* we currently only support format 0 kerning tables */
        if (format != 0)
            goto NextTable;

        /* only use horizontal kerning tables */
        if ((coverage & 3U) != 0x0001 ||
            p + 8 > p_next)
            goto NextTable;

        num_pairs = FT_NEXT_USHORT(p);
        p += 6;

        if ((p_next - p) < 6 * (int)num_pairs) /* handle broken count */
            num_pairs = (FT_UInt)((p_next - p) / 6);

        avail |= mask;

        /*
         * Now check whether the pairs in this table are ordered.
         * We then can use binary search.
         */
        if (num_pairs > 0)
        {
            FT_ULong count;
            FT_ULong old_pair;

            old_pair = FT_NEXT_ULONG(p);
            p += 2;

            for (count = num_pairs - 1; count > 0; count--)
            {
                FT_UInt32 cur_pair;

                cur_pair = FT_NEXT_ULONG(p);
                if (cur_pair <= old_pair)
                    break;

                p += 2;
                old_pair = cur_pair;
            }

            if (count == 0)
                ordered |= mask;
        }

    NextTable:
        p = p_next;
    }

    face->num_kern_tables = nn;
    face->kern_avail_bits = avail;
    face->kern_order_bits = ordered;

Exit:
    return error;
}
