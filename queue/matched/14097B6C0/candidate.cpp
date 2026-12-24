typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef char FT_Char;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef int FT_Error;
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

// FreeType FT_Stream_ReadUShort (ftstream.c), inlined
static __forceinline FT_UShort FT_Stream_ReadUShort(FT_Stream stream, FT_Error* error)
{
    FT_Byte reads[2];
    FT_Byte* p = 0;
    FT_UShort result = 0;

    *error = 0;

    if (stream->pos + 1 < stream->size)
    {
        if (stream->read)
        {
            if (stream->read(stream, stream->pos, reads, 2L) != 2L)
                goto Fail;

            p = reads;
        }
        else
            p = stream->base + stream->pos;

        if (p)
            result = FT_NEXT_USHORT(p);
    }
    else
        goto Fail;

    stream->pos += 2;

    return result;

Fail:
    *error = 0x55; /* Invalid_Stream_Operation */

    return 0;
}
#define FT_READ_USHORT(var) (var = FT_Stream_ReadUShort(stream, &error), error != 0)
#define FT_STREAM_POS() (stream->pos)
// FreeType FT_Stream_Skip (ftstream.c), inlined
static __forceinline FT_Error FT_Stream_Skip(FT_Stream stream, FT_Long distance)
{
    if (distance < 0)
        return 0x55;

    return FT_Stream_Seek(stream, (FT_ULong)(stream->pos + distance));
}
#define FT_STREAM_SKIP(distance) FT_SET_ERROR(FT_Stream_Skip(stream, distance))

struct TT_FaceRec_FT;
typedef TT_FaceRec_FT* TT_Face;
typedef FT_Error (*TT_Loader_GotoTableFunc)(TT_Face face, FT_ULong tag, FT_Stream stream, FT_ULong* length);

// FreeType TT_Post_25Rec / TT_Post_NamesRec (tttypes.h)
struct TT_Post_25Rec_FT
{
    FT_UShort num_glyphs;                   // 0x00
    FT_Char* offsets;                       // 0x08
};
typedef TT_Post_25Rec_FT* TT_Post_25;
struct TT_Post_NamesRec_FT
{
    FT_Bool loaded;                         // 0x00
    union
    {
        TT_Post_25Rec_FT format_25;
        FT_Byte format_20[0x18];
    } names;                                // 0x08
};

// FreeType TT_FaceRec, the fields used here
struct TT_FaceRec_FT
{
    FT_Byte pad_0[0xA0];
    FT_Stream stream;                       // 0xA0 root.stream
    FT_Byte pad_A8[0x174 - 0xA8];
    FT_UShort numGlyphs;                    // 0x174 max_profile.numGlyphs
    FT_Byte pad_176[0x270 - 0x176];
    FT_Fixed FormatType;                    // 0x270 postscript.FormatType
    FT_Byte pad_274[0x2A0 - 0x274];
    TT_Loader_GotoTableFunc goto_table;     // 0x2A0
    FT_Byte pad_2A8[0x350 - 0x2A8];
    TT_Post_NamesRec_FT postscript_names;   // 0x350
};

#define TTAG_post 0x706F7374UL

// FreeType load_format_20 (ttpost.c)
FT_Error sub_000000014097B260(TT_Face face, FT_Stream stream, FT_ULong post_limit);   // 0x000000014097B260

// FreeType load_format_25 (ttpost.c)
static __forceinline FT_Error load_format_25(TT_Face face, FT_Stream stream, FT_ULong post_limit)
{
    FT_Memory memory = stream->memory;
    FT_Error error;

    FT_Int num_glyphs;
    FT_Char* offset_table = 0;

    (void)post_limit;

    /* UNDOCUMENTED!  This value appears only in the Apple TT specs. */
    if (FT_READ_USHORT(num_glyphs))
        goto Exit;

    /* check the number of glyphs */
    if (num_glyphs > face->numGlyphs ||
        num_glyphs > 258 ||
        num_glyphs < 1)
    {
        error = 3; /* Invalid_File_Format */
        goto Exit;
    }

    if (FT_NEW_ARRAY(offset_table, num_glyphs) ||
        FT_STREAM_READ(offset_table, num_glyphs))
        goto Fail;

    /* now check the offset table */
    {
        FT_Int n;

        for (n = 0; n < num_glyphs; n++)
        {
            FT_Long idx = (FT_Long)n + offset_table[n];

            if (idx < 0 || idx > num_glyphs)
            {
                error = 3; /* Invalid_File_Format */
                goto Fail;
            }
        }
    }

    /* OK, set table fields and exit successfully */
    {
        TT_Post_25 table = &face->postscript_names.names.format_25;

        table->num_glyphs = (FT_UShort)num_glyphs;
        table->offsets = offset_table;
    }

    return 0;

Fail:
    FT_FREE(offset_table);

Exit:
    return error;
}

// FreeType load_post_names (ttpost.c)
// 0x000000014097B6C0
FT_Error sub_000000014097B6C0(TT_Face face)
{
    FT_Stream stream;
    FT_Error error;
    FT_Fixed format;
    FT_ULong post_len;
    FT_ULong post_limit;

    /* get a stream for the face's resource */
    stream = face->stream;

    /* seek to the beginning of the PS names table */
    error = face->goto_table(face, TTAG_post, stream, &post_len);
    if (error)
        goto Exit;

    post_limit = FT_STREAM_POS() + post_len;

    format = face->FormatType;

    /* go to beginning of subtable */
    if (FT_STREAM_SKIP(32))
        goto Exit;

    /* now read postscript table */
    if (format == 0x00020000L)
        error = sub_000000014097B260(face, stream, post_limit);
    else if (format == 0x00025000L)
        error = load_format_25(face, stream, post_limit);
    else
        error = 3; /* Invalid_File_Format */

    face->postscript_names.loaded = 1;

Exit:
    return error;
}
