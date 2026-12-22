typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef int FT_Error;
typedef void* FT_Pointer;
struct FT_MemoryRec_;
typedef FT_MemoryRec_* FT_Memory;

typedef const char* (*PS_GetGlyphNameFunc)(FT_Pointer data, FT_UInt string_index);
typedef void (*PS_FreeGlyphNameFunc)(FT_Pointer data, const char* name);

struct PS_UnicodesRec_FT;
typedef PS_UnicodesRec_FT* PS_Unicodes;

// FreeType FT_Service_PsCMapsRec (svpscmap.h)
struct FT_Service_PsCMapsRec_FT
{
    void* unicode_value;                    // 0x00
    FT_Error (*unicodes_init)(FT_Memory memory, PS_Unicodes unicodes, FT_UInt num_glyphs,
                              PS_GetGlyphNameFunc get_glyph_name, PS_FreeGlyphNameFunc free_glyph_name,
                              FT_Pointer glyph_data);   // 0x08
};
typedef const FT_Service_PsCMapsRec_FT* FT_Service_PsCMaps;

// FreeType T1_FaceRec, the fields used here
struct T1_FaceRec_FT
{
    FT_Long num_faces;                      // 0x00
    FT_Long face_index;                     // 0x04
    FT_Long face_flags;                     // 0x08
    FT_Long style_flags;                    // 0x0C
    FT_Long num_glyphs;                     // 0x10
    FT_Byte pad_14[0x98 - 0x14];
    FT_Memory memory;                       // 0x98
    FT_Byte pad_A0[0x240 - 0xA0];
    FT_Long type1_num_glyphs;               // 0x240 type1.num_glyphs
    FT_Byte pad_244[0x298 - 0x248];
    void* psnames;                          // 0x298
};
typedef T1_FaceRec_FT* T1_Face;

// FreeType FT_CMapRec: charmap.face first
struct PS_UnicodesRec_FT
{
    T1_Face face;                           // 0x00 cmap.charmap.face
};

#define FT_CMAP_FACE(x) (((PS_UnicodesRec_FT*)(x))->face)
#define FT_FACE_MEMORY(x) ((x)->memory)

// FreeType t1_get_glyph_name (t1cmap.c)
void* sub_00000001409F45C0(void* pArg1, void* pArg2);   // 0x00000001409F45C0
// iblis: differs this unit's own view of the types; same registers and sizes

// FreeType t1_cmap_unicode_init (t1cmap.c)
// 0x00000001409F45D0
FT_Error sub_00000001409F45D0(PS_Unicodes unicodes, FT_Pointer pointer)
{
    T1_Face face = (T1_Face)FT_CMAP_FACE(unicodes);
    FT_Memory memory = FT_FACE_MEMORY(face);
    FT_Service_PsCMaps psnames = (FT_Service_PsCMaps)face->psnames;

    (void)pointer;

    return psnames->unicodes_init(memory,
                                  unicodes,
                                  face->type1_num_glyphs,
                                  (PS_GetGlyphNameFunc)&sub_00000001409F45C0,
                                  (PS_FreeGlyphNameFunc)0,
                                  (FT_Pointer)face);
}
