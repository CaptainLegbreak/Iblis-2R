// FreeType 2.9.1 afmparse.c, afm_parse_kern_pairs.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef unsigned long long FT_Offset;

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" void qsort(void* pBase, unsigned long long nCount, unsigned long long nSize, int (*pfnCompare)(const void*, const void*));

typedef struct FT_MemoryRec_* FT_Memory;
typedef void* (*FT_Alloc_Func)(FT_Memory memory, long size);
typedef void (*FT_Free_Func)(FT_Memory memory, void* block);
typedef void* (*FT_Realloc_Func)(FT_Memory memory, long cur_size, long new_size, void* block);

// FreeType FT_MemoryRec (ftsystem.h)
struct FT_MemoryRec_
{
    void* user;                             // 0x00
    FT_Alloc_Func alloc;                    // 0x08
    FT_Free_Func free;                      // 0x10
    FT_Realloc_Func realloc;                // 0x18
};

template <typename T>
inline T* cplusplus_typeof(T*, void* v) { return static_cast<T*>(v); }

#define FT_Err_Ok 0
#define FT_MEM_SET_ERROR(cond) ((cond), error != 0)
#define FT_ASSIGNP(p, val) (p) = cplusplus_typeof((p), (val))
#define FT_ASSIGNP_INNER(p, exp) FT_ASSIGNP(p, exp)
#define FT_INT_MAX 2147483647
#define FT_MEM_ZERO(dest, count) memset(dest, 0, (FT_Offset)(count))
#define FT_MEM_NEW_ARRAY(ptr, count) FT_ASSIGNP_INNER(ptr, ft_mem_realloc(memory, sizeof(*(ptr)), 0, (FT_Long)(count), 0, &error))
#define FT_NEW_ARRAY(ptr, count) FT_MEM_SET_ERROR(FT_MEM_NEW_ARRAY(ptr, count))

static inline FT_Pointer ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error* p_error)
{
    FT_Error error = FT_Err_Ok;

    if (cur_count < 0 || new_count < 0 || item_size < 0)
    {
        error = 6;
    }
    else if (new_count == 0 || item_size == 0)
    {
        if (block)
            memory->free(memory, block);
        block = 0;
    }
    else if (new_count > FT_INT_MAX / item_size)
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
        FT_Pointer block2;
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

static inline FT_Pointer ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error* p_error)
{
    FT_Error error = FT_Err_Ok;

    block = ft_mem_qrealloc(memory, item_size, cur_count, new_count, block, &error);
    if (!error && new_count > cur_count)
        FT_MEM_ZERO((char*)block + cur_count * item_size, (new_count - cur_count) * item_size);

    *p_error = error;
    return block;
}

// FreeType AFM_StreamRec (afmparse.c)
struct AFM_StreamRec_FT
{
    FT_Byte* cursor;                        // 0x00
    FT_Byte* base;                          // 0x08
    FT_Byte* limit;                         // 0x10
    int status;                             // 0x18
};
typedef AFM_StreamRec_FT* AFM_Stream;

enum
{
    AFM_STREAM_STATUS_NORMAL,
    AFM_STREAM_STATUS_EOC,
    AFM_STREAM_STATUS_EOL,
    AFM_STREAM_STATUS_EOF
};

#define EOF (-1)
#define AFM_IS_NEWLINE(ch) ((ch) == '\r' || (ch) == '\n')
#define AFM_IS_EOF(ch) ((ch) == EOF || (ch) == '\x1a')
#define AFM_IS_SPACE(ch) ((ch) == ' ' || (ch) == '\t')
#define AFM_IS_SEP(ch) ((ch) == ';')
#define AFM_GETC() (((stream)->cursor < (stream)->limit) ? *(stream)->cursor++ : EOF)
#define AFM_STREAM_KEY_BEGIN(stream) (char*)((stream)->cursor - 1)
#define AFM_STATUS_EOC(stream) ((stream)->status >= AFM_STREAM_STATUS_EOC)

// FreeType afm_stream_skip_spaces (afmparse.c)
static __forceinline int afm_stream_skip_spaces(AFM_Stream stream)
{
    int ch = 0; /* make stupid compiler happy */

    if (AFM_STATUS_EOC(stream))
        return ';';

    while (1)
    {
        ch = AFM_GETC();
        if (!AFM_IS_SPACE(ch))
            break;
    }

    if (AFM_IS_NEWLINE(ch))
        stream->status = AFM_STREAM_STATUS_EOL;
    else if (AFM_IS_SEP(ch))
        stream->status = AFM_STREAM_STATUS_EOC;
    else if (AFM_IS_EOF(ch))
        stream->status = AFM_STREAM_STATUS_EOF;

    return ch;
}



#define AFM_STREAM_KEY_LEN(stream, key) (FT_Offset)((char*)(stream)->cursor - key - 1)
#define AFM_STATUS_EOL(stream) ((stream)->status >= AFM_STREAM_STATUS_EOL)
#define AFM_STATUS_EOF(stream) ((stream)->status >= AFM_STREAM_STATUS_EOF)

// FreeType AFM_ValueRec (afm.h)
struct AFM_ValueRec_FT
{
    int type;                               // 0x00 AFM_ValueType
    union
    {
        char* s;
        FT_Fixed f;
        FT_Int i;
        FT_UInt u;
        FT_Bool b;
    } u;                                    // 0x08
};
typedef AFM_ValueRec_FT* AFM_Value;

enum
{
    AFM_VALUE_TYPE_STRING,
    AFM_VALUE_TYPE_NAME,
    AFM_VALUE_TYPE_FIXED,
    AFM_VALUE_TYPE_INTEGER,
    AFM_VALUE_TYPE_BOOL,
    AFM_VALUE_TYPE_INDEX
};

// FreeType AFM_KernPairRec (t1types.h)
struct AFM_KernPairRec_FT
{
    FT_UInt index1;                         // 0x00
    FT_UInt index2;                         // 0x04
    FT_Int x;                               // 0x08
    FT_Int y;                               // 0x0C
};
typedef AFM_KernPairRec_FT* AFM_KernPair;

// FreeType AFM_FontInfoRec (t1types.h)
struct AFM_FontInfoRec_FT
{
    FT_Bool IsCIDFont;                      // 0x00
    FT_Long FontBBox[4];                    // 0x04 FT_BBox
    FT_Fixed Ascender;                      // 0x14
    FT_Fixed Descender;                     // 0x18
    void* TrackKerns;                       // 0x20
    FT_UInt NumTrackKern;                   // 0x28
    AFM_KernPair KernPairs;                 // 0x30
    FT_UInt NumKernPair;                    // 0x38
};
typedef AFM_FontInfoRec_FT* AFM_FontInfo;

// FreeType AFM_ParserRec (psaux.h)
struct AFM_ParserRec_FT
{
    FT_Memory memory;                       // 0x00
    AFM_Stream stream;                      // 0x08
    AFM_FontInfo FontInfo;                  // 0x10
    FT_Int (*get_index)(const char* name, FT_Offset len, void* user_data);   // 0x18
    void* user_data;                        // 0x20
};
typedef AFM_ParserRec_FT* AFM_Parser;

// FreeType AFM_Token (afmparse.h), the values this function uses
enum
{
    AFM_TOKEN_ENDFONTMETRICS = 0x14,
    AFM_TOKEN_ENDKERNDATA = 0x15,
    AFM_TOKEN_ENDKERNPAIRS = 0x16,
    AFM_TOKEN_KP = 0x22,
    AFM_TOKEN_KPH = 0x23,
    AFM_TOKEN_KPX = 0x24,
    AFM_TOKEN_KPY = 0x25,
    AFM_TOKEN_UNKNOWN = 0x4B
};
typedef int AFM_Token;

// Defined here with their bodies: the link saw that they leave rcx alone.
// FreeType afm_stream_read_string (afmparse.c)
// 0x000000014097D990
static __declspec(noinline) char* sub_000000014097D990(AFM_Stream stream)
{
    char* str;

    afm_stream_skip_spaces(stream);
    if (AFM_STATUS_EOL(stream))
        return 0;

    str = AFM_STREAM_KEY_BEGIN(stream);

    /* scan to eol */
    while (1)
    {
        int ch = AFM_GETC();

        if (AFM_IS_NEWLINE(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOL;
            break;
        }
        else if (AFM_IS_EOF(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOF;
            break;
        }
    }

    return str;
}

// FreeType afm_stream_read_one (afmparse.c)
// 0x000000014097D8D0
static __declspec(noinline) char* sub_000000014097D8D0(AFM_Stream stream)
{
    char* str;

    afm_stream_skip_spaces(stream);
    if (AFM_STATUS_EOC(stream))
        return 0;

    str = AFM_STREAM_KEY_BEGIN(stream);

    while (1)
    {
        int ch = AFM_GETC();

        if (AFM_IS_SPACE(ch))
            break;
        else if (AFM_IS_NEWLINE(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOL;
            break;
        }
        else if (AFM_IS_SEP(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOC;
            break;
        }
        else if (AFM_IS_EOF(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOF;
            break;
        }
    }

    return str;
}

// FreeType afm_parser_read_vals (afmparse.c)
FT_Int sub_000000014097DA30(AFM_Parser parser, AFM_Value vals, FT_Int n);   // 0x000000014097DA30
// FreeType afm_tokenize (afmparse.c)
int sub_000000014097DC40(const char* szName, unsigned long long nLength);   // 0x000000014097DC40
// FreeType afm_compare_kern_pairs (afmparse.c)
int sub_000000014097DF90(const void* a, const void* b);   // 0x000000014097DF90

// FreeType afm_next_key (afmparse.c), with line set
static __forceinline char* afm_next_key(AFM_Parser parser, FT_Bool line, FT_Offset* len)
{
    AFM_Stream stream = parser->stream;
    char* key = 0;

    if (line)
    {
        while (1)
        {
            if (!AFM_STATUS_EOL(stream))
                sub_000000014097D990(stream);

            stream->status = AFM_STREAM_STATUS_NORMAL;
            key = sub_000000014097D8D0(stream);

            if (!key && !AFM_STATUS_EOF(stream) && AFM_STATUS_EOL(stream))
                continue;

            break;
        }
    }

    if (len)
        *len = (key) ? AFM_STREAM_KEY_LEN(stream, key) : 0;

    return key;
}

// FreeType afm_parser_read_int (afmparse.c)
static __forceinline FT_Error afm_parser_read_int(AFM_Parser parser, FT_Int* aint)
{
    AFM_ValueRec_FT val;

    val.type = AFM_VALUE_TYPE_INTEGER;

    if (sub_000000014097DA30(parser, &val, 1) == 1)
    {
        *aint = val.u.i;
        return FT_Err_Ok;
    }
    else
        return 0xA0;
}

// FreeType afm_parse_kern_pairs (afmparse.c)
// 0x000000014097DFB0
FT_Error sub_000000014097DFB0(AFM_Parser parser)
{
    AFM_FontInfo fi = parser->FontInfo;
    AFM_KernPair kp;
    char* key;
    FT_Offset len;
    int n = -1;
    FT_Int tmp;

    if (afm_parser_read_int(parser, &tmp))
        goto Fail;

    if (tmp < 0)
        goto Fail;

    fi->NumKernPair = (FT_UInt)tmp;

    if (fi->NumKernPair)
    {
        FT_Memory memory = parser->memory;
        FT_Error error;

        if (FT_NEW_ARRAY(fi->KernPairs, fi->NumKernPair))
            return error;
    }

    while ((key = afm_next_key(parser, 1, &len)) != 0)
    {
        AFM_Token token = sub_000000014097DC40(key, len);

        switch (token)
        {
        case AFM_TOKEN_KP:
        case AFM_TOKEN_KPX:
        case AFM_TOKEN_KPY:
        {
            FT_Int r;
            AFM_ValueRec_FT shared_vals[4];

            n++;

            if (n >= (int)fi->NumKernPair)
                goto Fail;

            kp = fi->KernPairs + n;

            shared_vals[0].type = AFM_VALUE_TYPE_INDEX;
            shared_vals[1].type = AFM_VALUE_TYPE_INDEX;
            shared_vals[2].type = AFM_VALUE_TYPE_INTEGER;
            shared_vals[3].type = AFM_VALUE_TYPE_INTEGER;
            r = sub_000000014097DA30(parser, shared_vals, 4);
            if (r < 3)
                goto Fail;

            kp->index1 = shared_vals[0].u.u;
            kp->index2 = shared_vals[1].u.u;
            if (token == AFM_TOKEN_KPY)
            {
                FT_Int y = shared_vals[2].u.i;
                kp->x = 0;
                kp->y = y;
            }
            else
            {
                kp->x = shared_vals[2].u.i;
                kp->y = (token == AFM_TOKEN_KP && r == 4) ? shared_vals[3].u.i : 0;
            }
        }
        break;

        case AFM_TOKEN_ENDKERNPAIRS:
        case AFM_TOKEN_ENDKERNDATA:
        case AFM_TOKEN_ENDFONTMETRICS:
            fi->NumKernPair = n + 1;
            qsort(fi->KernPairs, fi->NumKernPair, sizeof(AFM_KernPairRec_FT), sub_000000014097DF90);
            return FT_Err_Ok;

        case AFM_TOKEN_UNKNOWN:
            break;

        default:
            goto Fail;
        }
    }

Fail:
    return 0xA0;
}
