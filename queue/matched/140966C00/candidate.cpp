extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memcpy)
typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef unsigned long FT_ULong;
typedef long FT_Long;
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


// FreeType FT_FaceRec, up to num_glyphs
struct FT_FaceRec_FT
{
    FT_Long num_faces;                      // 0x00
    FT_Long face_index;                     // 0x04
    FT_Long face_flags;                     // 0x08
    FT_Long style_flags;                    // 0x0C
    FT_Long num_glyphs;                     // 0x10
};
// FreeType TT_CMapRec: FT_CMapRec (charmap, clazz), then the table data
struct TT_CMapRec_FT
{
    FT_FaceRec_FT* face;                    // 0x00
    int encoding;                           // 0x08
    unsigned short platform_id;             // 0x0C
    unsigned short encoding_id;             // 0x0E
    void* clazz;                            // 0x10
    FT_Byte* data;                          // 0x18
    int flags;                              // 0x20
};
// FreeType TT_CMap12Rec (also used for format 13)
struct TT_CMap12Rec_FT
{
    TT_CMapRec_FT cmap;                     // 0x00
    FT_Bool valid;                          // 0x28
    FT_ULong cur_charcode;                  // 0x2C
    FT_UInt cur_gindex;                     // 0x30
    FT_ULong cur_group;                     // 0x34
    FT_ULong num_groups;                    // 0x38
};
typedef int FT_Int;
// FreeType TT_FaceRec, only the cmap table fields
struct TT_FaceRec_FT
{
    FT_FaceRec_FT root;                     // 0x000
    char unk0x014[0x290 - 0x14];
    FT_Byte* cmap_table;                    // 0x290
    FT_ULong cmap_size;                     // 0x298
};
// FreeType TT_CMap4Rec
struct TT_CMap4Rec_FT
{
    TT_CMapRec_FT cmap;                     // 0x00
    FT_UInt32 cur_charcode;                 // 0x28
    FT_UInt cur_gindex;                     // 0x2C
    FT_UInt num_ranges;                     // 0x30
    FT_UInt cur_range;                      // 0x34
    FT_UInt cur_start;                      // 0x38
    FT_UInt cur_end;                        // 0x3C
    FT_Int cur_delta;                       // 0x40
    FT_Byte* cur_values;                    // 0x48
};

typedef unsigned short FT_UInt16;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef int FT_Int32;
// FreeType FT_MemoryRec and the inlined ft_mem_free / FT_FREE
struct FT_MemoryRec_FT;
typedef FT_MemoryRec_FT* FT_Memory;
typedef void* (*FT_Alloc_Func)(FT_Memory memory, long size);
typedef void (*FT_Free_Func)(FT_Memory memory, void* block);
typedef void* (*FT_Realloc_Func)(FT_Memory memory, long cur_size, long new_size, void* block);
struct FT_MemoryRec_FT
{
    void* user;                             // 0x00
    FT_Alloc_Func alloc;                    // 0x08
    FT_Free_Func free;                      // 0x10
    FT_Realloc_Func realloc;                // 0x18
};
static inline void ft_mem_free(FT_Memory memory, const void* P)
{
    if (P)
        memory->free(memory, (void*)P);
}
#define FT_MEM_FREE(ptr) do { ft_mem_free(memory, (ptr)); (ptr) = 0; } while (0)
#define FT_FREE(ptr) FT_MEM_FREE(ptr)

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
// FreeType FT_StreamRec
struct FT_StreamRec_FT;
typedef FT_StreamRec_FT* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)(FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count);
struct FT_StreamRec_FT
{
    unsigned char* base;                    // 0x00
    unsigned long size;                     // 0x08
    unsigned long pos;                      // 0x0C
    void* descriptor;                       // 0x10
    void* pathname;                         // 0x18
    FT_Stream_IoFunc read;                  // 0x20
    void* close;                            // 0x28
    FT_Memory memory;                       // 0x30
    unsigned char* cursor;                  // 0x38
    unsigned char* limit;                   // 0x40
};
// FreeType CFF_IndexRec
struct CFF_IndexRec_FT
{
    FT_Stream stream;                       // 0x00
    unsigned long start;                    // 0x08
    unsigned int hdr_size;                  // 0x0C
    unsigned int count;                     // 0x10
    unsigned char off_size;                 // 0x14
    unsigned long data_offset;              // 0x18
    unsigned long data_size;                // 0x1C
    unsigned long* offsets;                 // 0x20
    unsigned char* bytes;                   // 0x28
};
typedef CFF_IndexRec_FT* CFF_Index;
// FreeType FT_Stream_ReleaseFrame (ftstream.c)
static inline void FT_Stream_ReleaseFrame(FT_Stream stream, unsigned char** pbytes)
{
    if (stream && stream->read)
    {
        FT_Memory memory = stream->memory;

        FT_FREE(*pbytes);
    }
    *pbytes = 0;
}
#define FT_FRAME_RELEASE(bytes) FT_Stream_ReleaseFrame(stream, (unsigned char**)&(bytes))
#define FT_ZERO(p) memset((p), 0, sizeof(*(p)))
// FreeType cff_index_done (cffload.c)
static inline void cff_index_done(CFF_Index idx)
{
    if (idx->stream)
    {
        FT_Stream stream = idx->stream;
        FT_Memory memory = stream->memory;

        if (idx->bytes)
            FT_FRAME_RELEASE(idx->bytes);

        FT_FREE(idx->offsets);
        FT_ZERO(idx);
    }
}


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

FT_Error sub_0000000140966AE0(FT_Stream stream, FT_ULong count);   // 0x0000000140966AE0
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
// 0x0000000140966C00
FT_Error sub_0000000140966C00(FT_Stream stream, const FT_Frame_Field_FT* fields, void* structure)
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
            error = sub_0000000140966AE0(stream, fields->offset);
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
