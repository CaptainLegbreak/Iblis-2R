extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memcpy)
#include "/home/claude/scripts/ft/ftcmap.h"
typedef unsigned short FT_UInt16;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef int FT_Int32;
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/cffindex.h"

#define FT_NEXT_BYTE(buffer) ((unsigned char)*buffer++)
#define FT_PEEK_USHORT_LE(p) ((FT_UInt16)(FT_BYTE_U16(p, 1, 8) | FT_BYTE_U16(p, 0, 0)))
#define FT_PEEK_UOFF3(p) ((FT_UInt32)(FT_BYTE_U32(p, 0, 16) | FT_BYTE_U32(p, 1, 8) | FT_BYTE_U32(p, 2, 0)))
#define FT_PEEK_UOFF3_LE(p) ((FT_UInt32)(FT_BYTE_U32(p, 2, 16) | FT_BYTE_U32(p, 1, 8) | FT_BYTE_U32(p, 0, 0)))
#define FT_PEEK_ULONG_LE(p) ((FT_UInt32)(FT_BYTE_U32(p, 3, 24) | FT_BYTE_U32(p, 2, 16) | FT_BYTE_U32(p, 1, 8) | FT_BYTE_U32(p, 0, 0)))
#define FT_NEXT_USHORT_LE(buffer) ((unsigned short)(buffer += 2, FT_PEEK_USHORT_LE(buffer - 2)))
#define FT_NEXT_UOFF3(buffer) ((unsigned long)(buffer += 3, FT_PEEK_UOFF3(buffer - 3)))
#define FT_NEXT_UOFF3_LE(buffer) ((unsigned long)(buffer += 3, FT_PEEK_UOFF3_LE(buffer - 3)))
#define FT_NEXT_ULONG_LE(buffer) ((unsigned long)(buffer += 4, FT_PEEK_ULONG_LE(buffer - 4)))

// FreeType FT_Frame_Field
struct FT_Frame_Field_FT
{
    FT_Byte value;                          // 0x00
    FT_Byte size;                           // 0x01
    FT_UShort offset;                       // 0x02
};

enum
{
    ft_frame_end = 0,
    ft_frame_start = 4,
    ft_frame_byte = 8,
    ft_frame_schar = 9,
    ft_frame_ushort_be = 12,
    ft_frame_short_be = 13,
    ft_frame_ushort_le = 14,
    ft_frame_short_le = 15,
    ft_frame_ulong_be = 16,
    ft_frame_long_be = 17,
    ft_frame_ulong_le = 18,
    ft_frame_long_le = 19,
    ft_frame_uoff3_be = 20,
    ft_frame_off3_be = 21,
    ft_frame_uoff3_le = 22,
    ft_frame_off3_le = 23,
    ft_frame_bytes = 24,
    ft_frame_skip = 25
};

FT_Error sub_00000001409D96F0(FT_Stream stream, FT_ULong count);   // 0x00000001409D96F0
// iblis: differs FreeType FT_Stream_EnterFrame; this unit names the stream record FT_StreamRec_FT

// FreeType FT_Stream_ExitFrame (ftstream.c)
static inline void FT_Stream_ExitFrame(FT_Stream stream)
{
    if (stream->read)
    {
        FT_Memory memory = stream->memory;

        FT_FREE(stream->base);
    }
    stream->cursor = 0;
    stream->limit = 0;
}

// FreeType FT_Stream_ReadFields (ftstream.c)
// 0x00000001409D9810
FT_Error sub_00000001409D9810(FT_Stream stream, const FT_Frame_Field_FT* fields, void* structure)
{
    FT_Error error;
    FT_Bool frame_accessed = 0;
    FT_Byte* cursor;

    if (!fields)
        return 6;

    if (!stream)
        return 0x28;

    cursor = stream->cursor;

    error = 0;
    do
    {
        FT_ULong value;
        FT_Int sign_shift;
        FT_Byte* p;

        switch (fields->value)
        {
        case ft_frame_start:
            error = sub_00000001409D96F0(stream, fields->offset);
            if (error)
                goto Exit;

            frame_accessed = 1;
            cursor = stream->cursor;
            fields++;
            continue;

        case ft_frame_bytes:
        case ft_frame_skip:
            {
                FT_UInt len = fields->size;

                if (cursor + len > stream->limit)
                {
                    error = 0x55;
                    goto Exit;
                }

                if (fields->value == ft_frame_bytes)
                {
                    p = (FT_Byte*)structure + fields->offset;
                    memcpy(p, cursor, len);
                }
                cursor += len;
                fields++;
                continue;
            }

        case ft_frame_byte:
        case ft_frame_schar:
            value = FT_NEXT_BYTE(cursor);
            sign_shift = 24;
            break;

        case ft_frame_short_be:
        case ft_frame_ushort_be:
            value = FT_NEXT_USHORT(cursor);
            sign_shift = 16;
            break;

        case ft_frame_short_le:
        case ft_frame_ushort_le:
            value = FT_NEXT_USHORT_LE(cursor);
            sign_shift = 16;
            break;

        case ft_frame_long_be:
        case ft_frame_ulong_be:
            value = FT_NEXT_ULONG(cursor);
            sign_shift = 0;
            break;

        case ft_frame_long_le:
        case ft_frame_ulong_le:
            value = FT_NEXT_ULONG_LE(cursor);
            sign_shift = 0;
            break;

        case ft_frame_off3_be:
        case ft_frame_uoff3_be:
            value = FT_NEXT_UOFF3(cursor);
            sign_shift = 8;
            break;

        case ft_frame_off3_le:
        case ft_frame_uoff3_le:
            value = FT_NEXT_UOFF3_LE(cursor);
            sign_shift = 8;
            break;

        default:
            stream->cursor = cursor;
            goto Exit;
        }

        if (fields->value & 1)
            value = (FT_ULong)((FT_Int32)(value << sign_shift) >> sign_shift);

        p = (FT_Byte*)structure + fields->offset;
        switch (fields->size)
        {
        case 1:
            *(FT_Byte*)p = (FT_Byte)value;
            break;

        case 2:
            *(FT_UShort*)p = (FT_UShort)value;
            break;

        case 4:
            *(FT_UInt32*)p = (FT_UInt32)value;
            break;

        default:
            *(FT_ULong*)p = (FT_ULong)value;
        }

        fields++;
    }
    while (1);

Exit:
    if (frame_accessed)
        FT_Stream_ExitFrame(stream);

    return error;
}
