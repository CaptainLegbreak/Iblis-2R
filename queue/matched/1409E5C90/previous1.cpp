extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef char FT_String;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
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
// FreeType TT_NameRec
struct TT_NameRec_FT
{
    FT_UShort platformID;                   // 0x00
    FT_UShort encodingID;                   // 0x02
    FT_UShort languageID;                   // 0x04
    FT_UShort nameID;                       // 0x06
    FT_UShort stringLength;                 // 0x08
    FT_ULong stringOffset;                  // 0x0C
    FT_Byte* string;                        // 0x10
};
typedef TT_NameRec_FT* TT_Name;
// FreeType TT_FaceRec, only what this function uses
struct TT_FaceRec_GetName_FT
{
    char unk0x000[0x98];
    FT_Memory memory;                       // 0x098 (root.memory)
    char unk0x0A0[0x1D0 - 0xA0];
    FT_UShort num_names;                    // 0x1D0
    char unk0x1D2[0x1E8 - 0x1D2];
    TT_NameRec_FT* names;                   // 0x1E8 (name_table.names)
    char unk0x1F0[0x200 - 0x1F0];
    FT_Stream stream;                       // 0x200 (name_table.stream)
};

typedef FT_String* (*TT_Name_ConvertFunc)(TT_Name name, FT_Memory memory);

FT_String* sub_00000001409E5B50(TT_Name entry, FT_Memory memory);   // 0x00000001409E5B50
// iblis: differs FreeType prototype; this unit spells the record types its own way
FT_String* sub_00000001409E5C00(TT_Name entry, FT_Memory memory);   // 0x00000001409E5C00
// iblis: differs FreeType tt_name_ascii_from_other, used through the TT_Name_ConvertFunc pointer, so it takes the FreeType name record and memory types
FT_Error sub_00000001409D9670(FT_Stream stream, FT_ULong pos, FT_Byte* buffer, FT_ULong count);   // 0x00000001409D9670
// iblis: differs FreeType FT_Stream_ReadAt, declared with the FreeType FT_StreamRec that FT_Stream_Seek also uses here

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
#define FT_NEW_ARRAY(ptr, count) FT_MEM_SET_ERROR((ptr) = (FT_Byte*)ft_mem_realloc(memory, sizeof(*(ptr)), 0, (FT_Long)(count), 0, &error))

// FreeType FT_Stream_Seek (ftstream.c)
static inline FT_Error FT_Stream_Seek(FT_Stream stream, FT_ULong pos)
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
// FreeType FT_Stream_Read (ftstream.c)
static inline FT_Error FT_Stream_Read(FT_Stream stream, FT_Byte* buffer, FT_ULong count)
{
    return sub_00000001409D9670(stream, stream->pos, buffer, count);
}
#define FT_STREAM_SEEK(position) FT_MEM_SET_ERROR(error = FT_Stream_Seek(stream, position))
#define FT_STREAM_READ(buffer, count) FT_MEM_SET_ERROR(error = FT_Stream_Read(stream, (FT_Byte*)(buffer), count))

// FreeType tt_face_get_name (sfobjs.c)
// 0x00000001409E5C90
FT_Error sub_00000001409E5C90(TT_FaceRec_GetName_FT* face, FT_UShort nameid, FT_String** name)
{
    FT_Memory memory = face->memory;
    FT_Error error = 0;
    FT_String* result = 0;
    FT_UShort n;
    TT_Name rec;

    FT_Int found_apple = -1;
    FT_Int found_apple_roman = -1;
    FT_Int found_apple_english = -1;
    FT_Int found_win = -1;
    FT_Int found_unicode = -1;

    FT_Bool is_english = 0;

    TT_Name_ConvertFunc convert;

    rec = face->names;
    for (n = 0; n < face->num_names; n++, rec++)
    {
        if (rec->nameID == nameid && rec->stringLength > 0)
        {
            switch (rec->platformID)
            {
            case 0:
            case 2:
                found_unicode = n;
                break;

            case 1:
                if (rec->languageID == 0)
                    found_apple_english = n;
                else if (rec->encodingID == 0)
                    found_apple_roman = n;
                break;

            case 3:
                if (found_win == -1 || (rec->languageID & 0x3FF) == 0x009)
                {
                    switch (rec->encodingID)
                    {
                    case 0:
                    case 1:
                    case 10:
                        is_english = (FT_Bool)((rec->languageID & 0x3FF) == 0x009);
                        found_win = n;
                        break;

                    default:
                        ;
                    }
                }
                break;

            default:
                ;
            }
        }
    }

    found_apple = found_apple_roman;
    if (found_apple_english >= 0)
        found_apple = found_apple_english;

    convert = 0;
    if (found_win >= 0 && !(found_apple >= 0 && !is_english))
    {
        rec = face->names + found_win;
        switch (rec->encodingID)
        {
        case 1:
        case 0:
            convert = sub_00000001409E5B50;
            break;

        case 10:
            convert = sub_00000001409E5B50;
            break;

        default:
            ;
        }
    }
    else if (found_apple >= 0)
    {
        rec = face->names + found_apple;
        convert = sub_00000001409E5C00;
    }
    else if (found_unicode >= 0)
    {
        rec = face->names + found_unicode;
        convert = sub_00000001409E5B50;
    }

    if (rec && convert)
    {
        if (!rec->string)
        {
            FT_Stream stream = face->stream;

            if (FT_NEW_ARRAY(rec->string, rec->stringLength) ||
                FT_STREAM_SEEK(rec->stringOffset) ||
                FT_STREAM_READ(rec->string, rec->stringLength))
            {
                FT_FREE(rec->string);
                rec->stringLength = 0;
                result = 0;
                goto Exit;
            }
        }

        result = convert(rec, memory);
    }

Exit:
    *name = result;
    return error;
}
