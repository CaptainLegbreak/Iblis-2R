typedef int FT_Error;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef char FT_String;
typedef void* FT_Pointer;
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
// FreeType ft_mem_qalloc / ft_mem_alloc (ftutil.c), inlined by LTCG
static __forceinline void* ft_mem_qalloc(FT_Memory memory, long size, int* p_error)
{
    int error = 0;
    void* block = 0;
    if (size > 0)
    {
        block = memory->alloc(memory, size);
        if (!block)
            error = 0x40;
    }
    else if (size < 0)
        error = 6;
    *p_error = error;
    return block;
}
static __forceinline void* ft_mem_alloc(FT_Memory memory, long size, int* p_error)
{
    int error;
    void* block = ft_mem_qalloc(memory, size, &error);
    if (!error && size > 0)
        memset(block, 0, (unsigned long long)size);
    *p_error = error;
    return block;
}
#define FT_MEM_SET_ERROR(cond) ((cond), error != 0)
#define FT_ALLOC(ptr, size) FT_MEM_SET_ERROR((ptr) = (decltype(ptr))ft_mem_alloc(memory, (long)(size), &error))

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
// 0x0000000140970840
FT_String* sub_0000000140970840(FT_Memory memory, const FT_String* source)
{
    FT_Error error;
    FT_String* result;

    (void)FT_STRDUP(result, source);

    (void)error;

    return result;
}
