typedef int FT_Error;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef char FT_String;
typedef void* FT_Pointer;
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/ftalloc.h"
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long long __cdecl strlen(const char* psz);
#pragma intrinsic(strlen)

// FreeType ft_mem_dup (ftutil.c)
static __forceinline FT_Pointer ft_mem_dup(FT_Memory memory, const void* address, FT_ULong size, FT_Error* p_error)
{
    FT_Error error;
    FT_Pointer p = ft_mem_qalloc(memory, (FT_Long)size, &error);

    if (!error && address)
        memcpy(p, address, size);

    *p_error = error;
    return p;
}

// FreeType ft_mem_strdup (ftutil.c)
static __forceinline FT_Pointer ft_mem_strdup(FT_Memory memory, const char* str, FT_Error* p_error)
{
    FT_ULong len = str ? (FT_ULong)strlen(str) + 1 : 0;

    return ft_mem_dup(memory, str, len, p_error);
}
#define FT_MEM_STRDUP(dst, str) (dst) = (char*)ft_mem_strdup(memory, (const char*)(str), &error)
#define FT_STRDUP(dst, str) FT_MEM_SET_ERROR(FT_MEM_STRDUP(dst, str))

// FreeType cff_strcpy (cffobjs.c)
// 0x00000001409E3450
FT_String* sub_00000001409E3450(FT_Memory memory, const FT_String* source)
{
    FT_Error error;
    FT_String* result;

    (void)FT_STRDUP(result, source);

    (void)error;

    return result;
}
