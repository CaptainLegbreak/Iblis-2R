typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef char FT_String;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef long FT_Fixed;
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


// FreeType PS_FontInfoRec
struct PS_FontInfoRec_FT
{
    FT_String* version;                     // 0x00
    FT_String* notice;                      // 0x08
    FT_String* full_name;                   // 0x10
    FT_String* family_name;                 // 0x18
    FT_String* weight;                      // 0x20
    FT_Long italic_angle;                   // 0x28
    FT_Bool is_fixed_pitch;                 // 0x2C
    FT_Short underline_position;            // 0x2E
    FT_UShort underline_thickness;          // 0x30
};
// FreeType FT_Service_PsCMapsRec, up to adobe_std_strings
struct FT_Service_PsCMapsRec_FT
{
    void* unicode_value;                    // 0x00
    void* unicodes_init;                    // 0x08
    void* unicodes_char_index;              // 0x10
    void* unicodes_char_next;               // 0x18
    void* macintosh_name;                   // 0x20
    const char* (*adobe_std_strings)(FT_UInt string_index);   // 0x28
};
// FreeType CFF_FontRecDictRec, up to underline_thickness
struct CFF_FontRecDictRec_FI_FT
{
    FT_UInt version;                        // 0x00
    FT_UInt notice;                         // 0x04
    FT_UInt copyright;                      // 0x08
    FT_UInt full_name;                      // 0x0C
    FT_UInt family_name;                    // 0x10
    FT_UInt weight;                         // 0x14
    FT_Bool is_fixed_pitch;                 // 0x18
    FT_Fixed italic_angle;                  // 0x1C
    FT_Fixed underline_position;            // 0x20
    FT_Fixed underline_thickness;           // 0x24
};
// FreeType CFF_FontRec, only what this function uses
struct CFF_FontRec_FI_FT
{
    char unk0x0000[0x5C0];
    FT_UInt num_strings;                    // 0x05C0
    FT_Byte** strings;                      // 0x05C8
    char unk0x05D0[0x5E0 - 0x5D0];
    CFF_FontRecDictRec_FI_FT font_dict;     // 0x05E0 (top_font.font_dict)
    char unk0x0608[0x10E0 - 0x608];
    FT_Service_PsCMapsRec_FT* psnames;      // 0x10E0
    char unk0x10E8[0x10F0 - 0x10E8];
    PS_FontInfoRec_FT* font_info;           // 0x10F0
};
typedef CFF_FontRec_FI_FT* CFF_Font;
// FreeType CFF_FaceRec (a TT_FaceRec), only what this function uses
struct CFF_FaceRec_FI_FT
{
    char unk0x000[0x98];
    FT_Memory memory;                       // 0x098 (root.memory)
    char unk0x0A0[0x3A8 - 0xA0];
    CFF_Font extra_data;                    // 0x3A8 (extra.data)
};
typedef CFF_FaceRec_FI_FT* CFF_Face;

// FreeType cff_index_get_string / cff_index_get_sid_string (cffload.c)
static __forceinline FT_String* cff_index_get_string(CFF_Font font, FT_UInt element)
{
    return (element < font->num_strings) ? (FT_String*)font->strings[element] : 0;
}
static __forceinline FT_String* cff_index_get_sid_string(CFF_Font font, FT_UInt sid)
{
    if (sid == 0xFFFFU)
        return 0;

    if (sid > 390)
        return cff_index_get_string(font, sid - 391);

    if (!font->psnames)
        return 0;

    return (FT_String*)font->psnames->adobe_std_strings(sid);
}

// FreeType cff_ps_get_font_info (cffdrivr.c)
// 0x0000000140969330
FT_Error sub_0000000140969330(CFF_Face face, PS_FontInfoRec_FT* afont_info)
{
    CFF_Font cff = face->extra_data;
    FT_Error error = 0;

    if (cff && !cff->font_info)
    {
        CFF_FontRecDictRec_FI_FT* dict = &cff->font_dict;
        PS_FontInfoRec_FT* font_info = 0;
        FT_Memory memory = face->memory;

        if (FT_ALLOC(font_info, sizeof(*font_info)))
            goto Fail;

        font_info->version = cff_index_get_sid_string(cff, dict->version);
        font_info->notice = cff_index_get_sid_string(cff, dict->notice);
        font_info->full_name = cff_index_get_sid_string(cff, dict->full_name);
        font_info->family_name = cff_index_get_sid_string(cff, dict->family_name);
        font_info->weight = cff_index_get_sid_string(cff, dict->weight);
        font_info->italic_angle = dict->italic_angle;
        font_info->is_fixed_pitch = dict->is_fixed_pitch;
        font_info->underline_position = (FT_Short)dict->underline_position;
        font_info->underline_thickness = (FT_UShort)dict->underline_thickness;

        cff->font_info = font_info;
    }

    if (cff)
        *afont_info = *cff->font_info;

Fail:
    return error;
}
