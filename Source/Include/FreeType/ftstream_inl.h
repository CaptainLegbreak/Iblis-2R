#pragma once

#include "ftstream.h"

// FreeType frame operations (ftstream.c), after the FT_Stream_EnterFrame declaration
#define FT_SET_ERROR(expression) ((error = (expression)) != 0)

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
#define FT_FRAME_EXTRACT(size, bytes) FT_SET_ERROR(FT_Stream_ExtractFrame(stream, (FT_ULong)(size), (FT_Byte**)(void*)&(bytes)))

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
#define FT_FRAME_ENTER(size) FT_SET_ERROR(sub_0000000140966AE0(stream, (FT_ULong)(size)))
#define FT_FRAME_EXIT() FT_Stream_ExitFrame(stream)
