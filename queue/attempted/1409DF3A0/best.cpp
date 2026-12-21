extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
typedef unsigned char FT_Byte;
typedef char FT_String;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/ftalloc.h"
#include "/home/claude/scripts/ft/cffindex.h"

// FreeType CFF_FontRec, up to name_index
struct CFF_FontRec_NX_FT
{
    char unk0x00[0x30];
    CFF_IndexRec_FT name_index;             // 0x30
};
typedef CFF_FontRec_NX_FT* CFF_Font;

FT_Error sub_00000001409DF170(CFF_Index idx, FT_UInt element, FT_Byte** pbytes, FT_ULong* pbyte_len);   // 0x00000001409DF170

// FreeType cff_index_forget_element (cffload.c)
static inline void cff_index_forget_element(CFF_Index idx, FT_Byte** pbytes)
{
    if (idx->bytes == 0)
    {
        FT_Stream stream = idx->stream;

        FT_FRAME_RELEASE(*pbytes);
    }
}

// FreeType cff_index_get_name (cffload.c)
// 0x00000001409DF3A0
FT_String* sub_00000001409DF3A0(CFF_Font font, FT_UInt element)
{
    CFF_Index idx = &font->name_index;
    FT_Memory memory;
    FT_Byte* bytes;
    FT_ULong byte_len;
    FT_Error error;
    FT_String* name = 0;

    if (!idx->stream)
        goto Exit;

    memory = idx->stream->memory;

    error = sub_00000001409DF170(idx, element, &bytes, &byte_len);
    if (error)
        goto Exit;

    if (!FT_ALLOC(name, byte_len + 1))
    {
        if (byte_len)
            memcpy(name, bytes, byte_len);
        name[byte_len] = 0;
    }
    cff_index_forget_element(idx, &bytes);

Exit:
    return name;
}
