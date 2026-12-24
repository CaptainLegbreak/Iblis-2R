typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef long FT_Long;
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

#define FT_NEW(ptr) FT_ALLOC(ptr, sizeof(*(ptr)))

// FreeType PS_PrivateRec (0xC4 bytes; only passed through here)
struct PS_PrivateRec_FT
{
    char data[0xC4];
};
typedef PS_PrivateRec_FT* PS_Private;
struct CFF_SubFontRec_SI_FT;
typedef CFF_SubFontRec_SI_FT* CFF_SubFont;
// FreeType PSH_Globals_FuncsRec, up to create
struct PSH_Globals_FuncsRec_FT
{
    FT_Error (*create)(FT_Memory memory, PS_Private private_dict, void** aglobals);
};
typedef PSH_Globals_FuncsRec_FT* PSH_Globals_Funcs;
// FreeType CFF_InternalRec
struct CFF_InternalRec_FT
{
    void* topfont;                          // 0x000
    void* subfonts[256];                    // 0x008
};
typedef CFF_InternalRec_FT* CFF_Internal;
// FreeType CFF_FontRec, only what this function uses
struct CFF_FontRec_SI_FT
{
    char unk0x000[0x5E0];
    char top_font[0x8B0 - 0x5E0];           // 0x5E0 (a CFF_SubFontRec)
    FT_UInt num_subfonts;                   // 0x8B0
    CFF_SubFont subfonts[256];              // 0x8B8
};
typedef CFF_FontRec_SI_FT* CFF_Font;
// FreeType CFF_FaceRec, only what this function uses
struct CFF_FaceRec_SI_FT
{
    char unk0x000[0x98];
    FT_Memory memory;                       // 0x098 (root.memory)
    char unk0x0A0[0x3A8 - 0xA0];
    CFF_Font extra_data;                    // 0x3A8 (extra.data)
};
// FreeType FT_Size_InternalRec, up to module_data
struct FT_Size_InternalRec_SI_FT
{
    void* module_data;                      // 0x00
};
// FreeType CFF_SizeRec (an FT_SizeRec), only what this function uses
struct CFF_SizeRec_FT
{
    CFF_FaceRec_SI_FT* face;                // 0x00
    char unk0x08[0x38 - 0x8];
    FT_Size_InternalRec_SI_FT* internal;    // 0x38
    FT_ULong strike_index;                  // 0x40
};
typedef CFF_SizeRec_FT* CFF_Size;
typedef CFF_SizeRec_FT* FT_Size;

PSH_Globals_Funcs sub_0000000140970020(CFF_Size size);   // 0x0000000140970020
// iblis: differs FreeType cff_size_get_globals_funcs, called with the CFF size record
void sub_0000000140970150(CFF_SubFont subfont, PS_Private priv);   // 0x0000000140970150
// iblis: differs this unit names the subfont record by the fields cff_size_init reads

// FreeType cff_size_init (cffobjs.c)
// 0x0000000140970310
FT_Error sub_0000000140970310(FT_Size cffsize)
{
    CFF_Size size = (CFF_Size)cffsize;
    FT_Error error = 0;
    PSH_Globals_Funcs funcs = sub_0000000140970020(size);

    if (funcs)
    {
        CFF_FaceRec_SI_FT* face = cffsize->face;
        CFF_Font font = face->extra_data;
        CFF_Internal internal = 0;

        PS_PrivateRec_FT priv;
        FT_Memory memory = cffsize->face->memory;

        FT_UInt i;

        if (FT_NEW(internal))
            goto Exit;

        sub_0000000140970150((CFF_SubFont)&font->top_font, &priv);
        error = funcs->create(cffsize->face->memory, &priv, &internal->topfont);
        if (error)
            goto Exit;

        for (i = font->num_subfonts; i > 0; i--)
        {
            CFF_SubFont sub = font->subfonts[i - 1];

            sub_0000000140970150(sub, &priv);
            error = funcs->create(cffsize->face->memory, &priv, &internal->subfonts[i - 1]);
            if (error)
                goto Exit;
        }

        cffsize->internal->module_data = internal;
    }

    size->strike_index = 0xFFFFFFFFUL;

Exit:
    return error;
}
