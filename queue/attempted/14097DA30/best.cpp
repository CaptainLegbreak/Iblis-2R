typedef unsigned char FT_Bool;
typedef int FT_Int;
typedef long FT_Long;
typedef long FT_Fixed;
typedef int FT_Error;
typedef unsigned long long FT_Offset;
#include "/home/claude/scripts/ft/afmstream.h"
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/ftalloc.h"
#define FT_QALLOC(ptr, size) FT_MEM_SET_ERROR((ptr) = (decltype(ptr))ft_mem_qalloc(memory, (long)(size), &error))
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" int __cdecl strncmp(const char* psz1, const char* psz2, unsigned long long n);
#define ft_memcpy memcpy
#define ft_strncmp strncmp
#define FT_BOOL(x) ((FT_Bool)(x))

// FreeType AFM_ValueRec (afm.h)
struct AFM_ValueRec_FT
{
    int type;                               // 0x00 AFM_ValueType
    union
    {
        char* s;
        FT_Fixed f;
        FT_Int i;
        FT_Bool b;
    } u;                                    // 0x08
};
typedef AFM_ValueRec_FT* AFM_Value;

// FreeType AFM_ParserRec (psaux.h)
struct AFM_ParserRec_FT
{
    FT_Memory memory;                       // 0x00
    AFM_Stream stream;                      // 0x08
    void* FontInfo;                         // 0x10
    FT_Int (*get_index)(const char* name, FT_Offset len, void* user_data);   // 0x18
    void* user_data;                        // 0x20
};
typedef AFM_ParserRec_FT* AFM_Parser;

// FreeType afm_stream_read_one / afm_stream_read_string (afmparse.c)
char* sub_000000014097D8D0(AFM_Stream stream);   // 0x000000014097D8D0
char* sub_000000014097D990(AFM_Stream stream);   // 0x000000014097D990
// FreeType PS_Conv_ToFixed (psconv.c)
FT_Fixed sub_000000014097E850(FT_Byte** cursor, FT_Byte* limit, FT_Long power_ten);   // 0x000000014097E850
// FreeType PS_Conv_Strtol (psconv.c)
FT_Long sub_000000014097E6A0(FT_Byte** cursor, FT_Byte* limit, FT_Long base);   // 0x000000014097E6A0
// iblis: differs FreeType PS_Conv_Strtol takes FT_Byte pointers and returns an FT_Long

// FreeType PS_Conv_ToInt (psconv.c), inlined here
static __forceinline FT_Long PS_Conv_ToInt(FT_Byte** cursor, FT_Byte* limit)
{
    FT_Byte* p = *cursor;
    FT_Byte* curp;
    FT_Long num;

    curp = p;
    num = sub_000000014097E6A0(&p, limit, 10);

    if (p == curp)
        return 0;

    if (p < limit && *p == '#')
    {
        p++;

        curp = p;
        num = sub_000000014097E6A0(&p, limit, num);

        if (p == curp)
            return 0;
    }

    *cursor = p;

    return num;
}

#define AFM_STREAM_KEY_LEN(stream, key) (FT_Offset)((char*)(stream)->cursor - key - 1)

// FreeType afm_parser_read_vals (afmparse.c)
// 0x000000014097DA30
FT_Int sub_000000014097DA30(AFM_Parser parser, AFM_Value vals, FT_Int n)
{
    AFM_Stream stream = parser->stream;
    char* str;
    FT_Int i;

    for (i = 0; i < n; i++)
    {
        FT_Offset len;
        AFM_Value val = vals + i;

        if (val->type == 0) /* AFM_VALUE_TYPE_STRING */
            str = sub_000000014097D990(stream);
        else
            str = sub_000000014097D8D0(stream);

        if (!str)
            break;

        len = AFM_STREAM_KEY_LEN(stream, str);

        switch (val->type)
        {
        case 0: /* AFM_VALUE_TYPE_STRING */
        case 1: /* AFM_VALUE_TYPE_NAME */
        {
            FT_Memory memory = parser->memory;
            FT_Error error;

            if (!FT_QALLOC(val->u.s, len + 1))
            {
                ft_memcpy(val->u.s, str, len);
                val->u.s[len] = '\0';
            }
        }
        break;

        case 2: /* AFM_VALUE_TYPE_FIXED */
            val->u.f = sub_000000014097E850((FT_Byte**)(void*)&str, (FT_Byte*)str + len, 0);
            break;

        case 3: /* AFM_VALUE_TYPE_INTEGER */
            val->u.i = PS_Conv_ToInt((FT_Byte**)(void*)&str, (FT_Byte*)str + len);
            break;

        case 4: /* AFM_VALUE_TYPE_BOOL */
            val->u.b = FT_BOOL(len == 4 && !ft_strncmp(str, "true", 4));
            break;

        case 5: /* AFM_VALUE_TYPE_INDEX */
            if (parser->get_index)
                val->u.i = parser->get_index(str, len, parser->user_data);
            else
                val->u.i = 0;
            break;
        }
    }

    return i;
}
