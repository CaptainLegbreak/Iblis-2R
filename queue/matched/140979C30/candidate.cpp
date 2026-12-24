typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
// FreeType stream helpers for the TrueType loaders: needs FT_Byte, FT_UShort, FT_Long, FT_ULong, FT_Error typedefs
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
// FreeType ft_mem_qrealloc / ft_mem_realloc (ftutil.c)
static inline void* ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error* p_error)
{
    FT_Error error = 0;

    if (cur_count < 0 || new_count < 0 || item_size < 0)
    {
        error = 6;
    }
    else if (new_count == 0 || item_size == 0)
    {
        ft_mem_free(memory, block);
        block = 0;
    }
    else if (new_count > 0x7FFFFFFF / item_size)
    {
        error = 10;
    }
    else if (cur_count == 0)
    {
        block = memory->alloc(memory, new_count * item_size);
        if (block == 0)
            error = 0x40;
    }
    else
    {
        void* block2;
        FT_Long cur_size = cur_count * item_size;
        FT_Long new_size = new_count * item_size;

        block2 = memory->realloc(memory, cur_size, new_size, block);
        if (!block2)
            error = 0x40;
        else
            block = block2;
    }

    *p_error = error;
    return block;
}
static inline void* ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error* p_error)
{
    FT_Error error = 0;

    block = ft_mem_qrealloc(memory, item_size, cur_count, new_count, block, &error);
    if (!error && new_count > cur_count)
        memset((char*)block + cur_count * item_size, 0, (new_count - cur_count) * item_size);

    *p_error = error;
    return block;
}
#define FT_MEM_SET_ERROR(cond) ((cond), error != 0)
#define FT_NEW_ARRAY(ptr, count) FT_MEM_SET_ERROR((ptr) = (decltype(ptr))ft_mem_realloc(memory, sizeof(*(ptr)), 0, (FT_Long)(count), 0, &error))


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


FT_Error sub_0000000140966A60(FT_Stream stream, FT_ULong pos, FT_Byte* buffer, FT_ULong count);   // 0x0000000140966A60
// iblis: differs FreeType FT_Stream_ReadAt; this unit names the stream record FT_StreamRec_FT
FT_Error sub_0000000140966AE0(FT_Stream stream, FT_ULong count);   // 0x0000000140966AE0
// iblis: differs FreeType FT_Stream_EnterFrame; this unit names the stream record FT_StreamRec_FT
// needs FT_Stream, sub_0000000140966A60 (ReadAt) and sub_0000000140966AE0 (EnterFrame) declared first
#define FT_SET_ERROR(expression) ((error = (expression)) != 0)

// FreeType FT_Stream_Seek / FT_Stream_Read / FT_Stream_ExtractFrame (ftstream.c)
static __forceinline FT_Error FT_Stream_Seek(FT_Stream stream, FT_ULong pos)
{
    FT_Error error = 0;

    if (stream->read)
    {
        if (stream->read(stream, pos, 0, 0))
            error = 0x55;
    }
    else if (pos > stream->size)
    {
        error = 0x55;
    }

    if (!error)
        stream->pos = pos;

    return error;
}
static __forceinline FT_Error FT_Stream_Read(FT_Stream stream, FT_Byte* buffer, FT_ULong count)
{
    return sub_0000000140966A60(stream, stream->pos, buffer, count);
}
static __forceinline FT_Error FT_Stream_ExtractFrame(FT_Stream stream, FT_ULong count, FT_Byte** pbytes)
{
    FT_Error error;

    error = sub_0000000140966AE0(stream, count);
    if (!error)
    {
        *pbytes = (FT_Byte*)stream->cursor;

        stream->cursor = 0;
        stream->limit = 0;
    }

    return error;
}
#define FT_STREAM_SEEK(position) FT_SET_ERROR(FT_Stream_Seek(stream, position))
#define FT_STREAM_READ(buffer, count) FT_SET_ERROR(FT_Stream_Read(stream, (FT_Byte*)(buffer), count))
#define FT_FRAME_EXTRACT(size, bytes) FT_SET_ERROR(FT_Stream_ExtractFrame(stream, (FT_ULong)(size), (FT_Byte**)(void*)&(bytes)))



#define FT_BYTE_U16(p, i, s) ((unsigned short)(((const FT_Byte*)(p))[(i)]) << (s))
#define FT_PEEK_USHORT(p) ((unsigned short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_NEXT_USHORT(buffer) ((unsigned short)(buffer += 2, FT_PEEK_USHORT(buffer - 2)))

// FreeType FT_Stream_GetUShort (ftstream.c), inlined
static __forceinline FT_UShort FT_Stream_GetUShort(FT_Stream stream)
{
    FT_Byte* p;
    FT_UShort result;

    result = 0;
    p = stream->cursor;
    if (p + 1 < stream->limit)
        result = FT_NEXT_USHORT(p);
    stream->cursor = p;

    return result;
}

// FreeType FT_Stream_ExitFrame (ftstream.c), inlined
static __forceinline void FT_Stream_ExitFrame(FT_Stream stream)
{
    if (stream->read)
    {
        FT_Memory memory = stream->memory;

        FT_FREE(stream->base);
    }
    stream->cursor = 0;
    stream->limit = 0;
}
#define FT_GET_USHORT() FT_Stream_GetUShort(stream)
#define FT_FRAME_ENTER(size) FT_SET_ERROR(sub_0000000140966AE0(stream, (FT_ULong)(size)))
#define FT_FRAME_EXIT() FT_Stream_ExitFrame(stream)


// FreeType FT_Stream_ReadULong (ftstream.c), inlined
#define FT_BYTE_U32(p, i, s) ((FT_UInt32)(((const FT_Byte*)(p))[(i)]) << (s))
#define FT_PEEK_ULONG(p) ((FT_UInt32)(FT_BYTE_U32(p, 0, 24) | FT_BYTE_U32(p, 1, 16) | FT_BYTE_U32(p, 2, 8) | FT_BYTE_U32(p, 3, 0)))
#define FT_NEXT_ULONG(buffer) ((unsigned long)(buffer += 4, FT_PEEK_ULONG(buffer - 4)))
static __forceinline FT_ULong FT_Stream_ReadULong(FT_Stream stream, FT_Error* error)
{
    FT_Byte reads[4];
    FT_Byte* p = 0;
    FT_ULong result = 0;

    *error = 0;

    if (stream->pos + 3 < stream->size)
    {
        if (stream->read)
        {
            if (stream->read(stream, stream->pos, reads, 4L) != 4L)
                goto Fail;

            p = reads;
        }
        else
            p = stream->base + stream->pos;

        if (p)
            result = FT_NEXT_ULONG(p);
    }
    else
        goto Fail;

    stream->pos += 4;

    return result;

Fail:
    *error = 0x55; /* Invalid_Stream_Operation */

    return 0;
}
#define FT_READ_ULONG(var) (var = FT_Stream_ReadULong(stream, &error), error != 0)

// FreeType FT_Frame_Field (ftstream.h)
struct FT_Frame_Field_FT
{
    FT_Byte value;                          // 0x00
    FT_Byte size;                           // 0x01
    FT_UShort offset;                       // 0x02
};

// FreeType FT_Stream_ReadFields (ftstream.c)
FT_Error sub_0000000140966C00(FT_Stream stream, const FT_Frame_Field_FT* fields, void* structure);   // 0x0000000140966C00
// iblis: differs FreeType FT_Stream_ReadFields takes the stream, the frame field list and the target structure
#define FT_STREAM_READ_FIELDS(fields, object) FT_SET_ERROR(sub_0000000140966C00(stream, fields, object))

// FreeType table_dir_entry_fields (ttload.c, check_table_dir)
extern const FT_Frame_Field_FT g_000000014157D8B8[];   // 0x000000014157D8B8

// FreeType SFNT_HeaderRec (tttypes.h)
struct SFNT_HeaderRec_FT
{
    FT_ULong format_tag;                    // 0x00
    FT_UShort num_tables;                   // 0x04
    FT_UShort search_range;                 // 0x06
    FT_UShort entry_selector;               // 0x08
    FT_UShort range_shift;                  // 0x0A
    FT_ULong offset;                        // 0x0C
};
typedef SFNT_HeaderRec_FT* SFNT_Header;

// FreeType TT_TableRec (tttypes.h)
struct TT_TableRec_FT
{
    FT_ULong Tag;                           // 0x00
    FT_ULong CheckSum;                      // 0x04
    FT_ULong Offset;                        // 0x08
    FT_ULong Length;                        // 0x0C
};

#define TTAG_head 0x68656164UL
#define TTAG_bhed 0x62686564UL
#define TTAG_hmtx 0x686D7478UL
#define TTAG_vmtx 0x766D7478UL
#define TTAG_SING 0x53494E47UL
#define TTAG_META 0x4D455441UL

// FreeType check_table_dir (ttload.c)
// 0x0000000140979C30
FT_Error sub_0000000140979C30(SFNT_Header sfnt, FT_Stream stream, FT_UShort* valid)
{
    FT_Error error;
    FT_UShort nn, valid_entries = 0;
    FT_UInt has_head = 0, has_sing = 0, has_meta = 0;
    FT_ULong offset = sfnt->offset + 12;

    if (FT_STREAM_SEEK(offset))
        goto Exit;

    for (nn = 0; nn < sfnt->num_tables; nn++)
    {
        TT_TableRec_FT table;

        if (FT_STREAM_READ_FIELDS(g_000000014157D8B8, &table))
        {
            nn--;
            sfnt->num_tables = nn;
            break;
        }

        /* we ignore invalid tables */

        if (table.Offset > stream->size)
        {
            continue;
        }
        else if (table.Length > stream->size - table.Offset)
        {
            /* Some tables have such a simple structure that clipping its     */
            /* contents is harmless.                                          */
            if (table.Tag == TTAG_hmtx ||
                table.Tag == TTAG_vmtx)
                valid_entries++;
            else
            {
                continue;
            }
        }
        else
            valid_entries++;

        if (table.Tag == TTAG_head || table.Tag == TTAG_bhed)
        {
            FT_UInt32 magic;

            has_head = 1;

            /*
             * The table length should be 0x36, but certain font tools make it
             * 0x38, so we will just check that it is greater.
             */
            if (table.Length < 0x36)
            {
                error = 0x8E; /* Table_Missing */
                goto Exit;
            }

            if (FT_STREAM_SEEK(table.Offset + 12) ||
                FT_READ_ULONG(magic))
                goto Exit;

            if (FT_STREAM_SEEK(offset + (nn + 1) * 16))
                goto Exit;
        }
        else if (table.Tag == TTAG_SING)
            has_sing = 1;
        else if (table.Tag == TTAG_META)
            has_meta = 1;
    }

    *valid = valid_entries;

    if (!valid_entries)
    {
        error = 2; /* Unknown_File_Format */
        goto Exit;
    }

    /* if `sing' and `meta' tables are present, there is no `head' table */
    if (has_head || (has_sing && has_meta))
    {
        error = 0;
        goto Exit;
    }
    else
    {
        error = 0x8E; /* Table_Missing */
    }

Exit:
    return error;
}
