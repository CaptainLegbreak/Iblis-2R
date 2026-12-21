typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
#include "/home/claude/scripts/ft/ftmem.h"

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
struct Context_1409E2C30;
void* sub_00000001409E2C30(Context_1409E2C30* pContext);   // 0x00000001409E2C30

// FreeType cff_size_done (cffobjs.c)
// 0x00000001409E2CE0
void sub_00000001409E2CE0(FT_Size cffsize)
{
    FT_Memory memory = cffsize->face->memory;
    CFF_Size size = (CFF_Size)cffsize;
    CFF_Face face = (CFF_Face)size->face;
    CFF_Font font = (CFF_Font)face->extra_data;
    CFF_Internal internal = (CFF_Internal)cffsize->internal->module_data;

    if (internal)
    {
        PSH_Globals_Funcs funcs;

        funcs = (PSH_Globals_Funcs)sub_00000001409E2C30((Context_1409E2C30*)size);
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
