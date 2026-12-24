#pragma once

#include "ftstream.h"
#include "ftrealloc.h"

FT_Error sub_0000000140966AE0(FT_Stream stream, FT_ULong count);   // 0x0000000140966AE0
// iblis: differs FreeType FT_Stream_EnterFrame; this unit names the stream record FT_StreamRec_FT

#include "ftstream_inl.h"

#define FT_NEW_ARRAY(ptr, count) FT_MEM_SET_ERROR((ptr) = (decltype(ptr))ft_mem_realloc(memory, sizeof(*(ptr)), 0, (FT_Long)(count), 0, &error))

// FreeType FT_Stream_GetUShort (ftstream.c)
static __forceinline FT_UShort FT_Stream_GetUShort(FT_Stream stream)
{
    FT_Byte* p = stream->cursor;
    FT_UShort result = 0;

    if (p + 1 < stream->limit)
    {
        p += 2;
        result = (FT_UShort)((p[-2] << 8) | p[-1]);
    }
    stream->cursor = p;
    return result;
}
#define FT_GET_USHORT() FT_Stream_GetUShort(stream)
