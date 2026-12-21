typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef char FT_Char;
typedef char FT_String;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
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

// FreeType FT_Stream_ExitFrame (ftstream.c)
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
#define FT_FRAME_ENTER(size) FT_SET_ERROR(sub_00000001409D96F0(stream, (FT_ULong)(size)))
#define FT_FRAME_EXIT() FT_Stream_ExitFrame(stream)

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
typedef int (*char_type_func)(int c);

// FreeType get_win_string (sfobjs.c)
// 0x00000001409E4DD0
char* sub_00000001409E4DD0(FT_Memory memory, FT_Stream stream, TT_Name entry, char_type_func char_type, FT_Bool report_invalid_characters)
{
    FT_Error error = 0;

    char* result = 0;
    FT_String* r;
    FT_Char* p;
    FT_UInt len;

    (void)error;

    if (FT_ALLOC(result, entry->stringLength / 2 + 1))
        return 0;

    if (FT_STREAM_SEEK(entry->stringOffset) ||
        FT_FRAME_ENTER(entry->stringLength))
    {
        FT_FREE(result);
        entry->stringLength = 0;
        entry->stringOffset = 0;
        FT_FREE(entry->string);

        return 0;
    }

    r = (FT_String*)result;
    p = (FT_Char*)stream->cursor;

    for (len = entry->stringLength / 2; len > 0; len--, p += 2)
    {
        if (p[0] == 0)
        {
            if (char_type(p[1]))
                *r++ = p[1];
            else
            {
                if (report_invalid_characters)
                {
                    *r++ = p[1];
                }
            }
        }
    }
    *r = '\0';

    FT_FRAME_EXIT();

    return result;
}
