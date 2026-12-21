extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

typedef int FT_Error;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef unsigned int FT_UInt;
typedef unsigned short FT_UShort;
typedef unsigned char FT_Byte;
typedef char FT_String;

typedef struct FT_MemoryRec_* FT_Memory;
struct FT_MemoryRec_
{
    void* user;
    void* (*alloc)(FT_Memory memory, long size);
    void (*free)(FT_Memory memory, void* block);
    void* (*realloc)(FT_Memory memory, long cur_size, long new_size, void* block);
};

typedef struct TT_NameRec_
{
    FT_UShort platformID;
    FT_UShort encodingID;
    FT_UShort languageID;
    FT_UShort nameID;
    FT_UShort stringLength;
    FT_ULong stringOffset;
    FT_Byte* string;
} TT_NameRec, *TT_Name;

static __forceinline void* ft_mem_alloc(FT_Memory memory, FT_Long size, FT_Error* p_error)
{
    FT_Error error = 0;
    void* block = 0;
    if (size > 0)
    {
        block = memory->alloc(memory, size);
        if (block == 0)
            error = 0x40;
        else
            memset(block, 0, (unsigned long long)size);
    }
    else if (size < 0)
        error = 6;
    *p_error = error;
    return block;
}

// FreeType tt_name_ascii_from_utf16: a copy of a UTF-16BE name entry as ASCII, '?' for anything outside
// 32..127, stopping at the first zero.
// 0x00000001409E5B50
FT_String* sub_00000001409E5B50(TT_Name entry, FT_Memory memory)
{
    FT_String* string = 0;
    FT_UInt len, code, n;
    FT_Byte* read = (FT_Byte*)entry->string;
    FT_Error error;

    len = (FT_UInt)entry->stringLength / 2;

    string = (FT_String*)ft_mem_alloc(memory, (FT_Long)(len + 1), &error);
    if (error)
        return 0;

    for (n = 0; n < len; n++)
    {
        code = (read += 2, (FT_UShort)((read[-2] << 8) | read[-1]));
        if (code == 0)
            break;
        if (code < 32 || code > 127)
            code = '?';
        string[n] = (char)code;
    }

    string[n] = 0;

    return string;
}
