typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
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


// FreeType PSH_Globals_FuncsRec (pshints.h)
struct PSH_Globals_FuncsRec_FT
{
    void* create;                           // 0x00
    void* set_scale;                        // 0x08
    void (*destroy)(void* globals);         // 0x10
};
typedef PSH_Globals_FuncsRec_FT* PSH_Globals_Funcs;

// FreeType CFF_InternalRec (cffobjs.h)
struct CFF_InternalRec_FT
{
    void* topfont;                          // 0x00
    void* subfonts[256];                    // 0x08
};
typedef CFF_InternalRec_FT* CFF_Internal;

// FreeType CFF_FontRec (only num_subfonts)
struct CFF_FontRec_FT
{
    FT_Byte pad_0[0x8B0];
    FT_UInt num_subfonts;                   // 0x8B0
};
typedef CFF_FontRec_FT* CFF_Font;

// FreeType CFF_FaceRec (only memory and extra.data)
struct CFF_FaceRec_FT
{
    FT_Byte pad_0[0x98];
    FT_Memory memory;                       // 0x98
    FT_Byte pad_A0[0x3A8 - 0xA0];
    void* extra_data;                       // 0x3A8 extra.data
};
typedef CFF_FaceRec_FT* CFF_Face;

// FreeType FT_Size_InternalRec
struct FT_Size_InternalRec_FT
{
    void* module_data;                      // 0x00
};

// FreeType FT_SizeRec
struct FT_SizeRec_FT
{
    CFF_Face face;                          // 0x00
    FT_Byte pad_8[0x30];
    FT_Size_InternalRec_FT* internal;       // 0x38
};
typedef FT_SizeRec_FT* FT_Size;
typedef FT_SizeRec_FT* CFF_Size;

// FreeType cff_size_get_globals_funcs (cffobjs.c)
struct Context_140970020;
void* sub_0000000140970020(Context_140970020* pContext);   // 0x0000000140970020

// FreeType cff_size_done (cffobjs.c)
// 0x00000001409700D0
void sub_00000001409700D0(FT_Size cffsize)
{
    FT_Memory memory = cffsize->face->memory;
    CFF_Size size = (CFF_Size)cffsize;
    CFF_Face face = (CFF_Face)size->face;
    CFF_Font font = (CFF_Font)face->extra_data;
    CFF_Internal internal = (CFF_Internal)cffsize->internal->module_data;

    if (internal)
    {
        PSH_Globals_Funcs funcs;

        funcs = (PSH_Globals_Funcs)sub_0000000140970020((Context_140970020*)size);
        if (funcs)
        {
            FT_UInt i;

            funcs->destroy(internal->topfont);

            for (i = font->num_subfonts; i > 0; i--)
                funcs->destroy(internal->subfonts[i - 1]);
        }

        FT_FREE(internal);
    }
}
