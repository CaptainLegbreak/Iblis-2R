// FreeType outline, glyph loader, slot and size records for the PostScript builders (psobjs.c)
typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef short FT_Short;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Pos;
struct FT_MemoryRec_;
typedef FT_MemoryRec_* FT_Memory;

// FreeType FT_Vector / FT_BBox / FT_Outline (ftimage.h)
struct FT_Vector_FT
{
    FT_Pos x;                               // 0x00
    FT_Pos y;                               // 0x04
};
struct FT_BBox_FT
{
    FT_Pos xMin, yMin, xMax, yMax;          // 0x00
};
struct FT_Outline_FT
{
    FT_Short n_contours;                    // 0x00
    FT_Short n_points;                      // 0x02
    FT_Vector_FT* points;                   // 0x08
    char* tags;                             // 0x10
    FT_Short* contours;                     // 0x18
    FT_Int flags;                           // 0x20
};

// FreeType FT_GlyphLoadRec / FT_GlyphLoaderRec (ftgloadr.h)
struct FT_GlyphLoadRec_FT
{
    FT_Outline_FT outline;                  // 0x00
    FT_Vector_FT* extra_points;             // 0x28
    FT_Vector_FT* extra_points2;            // 0x30
    FT_UInt num_subglyphs;                  // 0x38
    void* subglyphs;                        // 0x40
};
typedef FT_GlyphLoadRec_FT* FT_GlyphLoad;
struct FT_GlyphLoaderRec_FT
{
    FT_Memory memory;                       // 0x00
    FT_UInt max_points;                     // 0x08
    FT_UInt max_contours;                   // 0x0C
    FT_UInt max_subglyphs;                  // 0x10
    FT_Bool use_extra;                      // 0x14
    FT_GlyphLoadRec_FT base;                // 0x18
    FT_GlyphLoadRec_FT current;             // 0x60
    void* other;                            // 0xA8
};
typedef FT_GlyphLoaderRec_FT* FT_GlyphLoader;

// FreeType FT_Slot_InternalRec (ftobjs.h)
struct FT_Slot_InternalRec_FT
{
    FT_GlyphLoader loader;                  // 0x00
    FT_UInt flags;                          // 0x08
    FT_Bool glyph_transformed;              // 0x0C
    FT_Byte glyph_matrix[0x10];             // 0x10
    FT_Vector_FT glyph_delta;               // 0x20
    void* glyph_hints;                      // 0x28
};

// FreeType FT_GlyphSlotRec (only internal)
struct FT_GlyphSlotRec_FT
{
    FT_Byte pad_0[0xF0];
    FT_Slot_InternalRec_FT* internal;       // 0xF0
};
typedef FT_GlyphSlotRec_FT* FT_GlyphSlot;

// FreeType FT_FaceRec (only memory)
struct FT_FaceRec_FT
{
    FT_Byte pad_0[0x98];
    FT_Memory memory;                       // 0x98
};
typedef FT_FaceRec_FT* FT_Face;

// FreeType FT_Size_InternalRec / FT_SizeRec (only internal)
struct FT_Size_InternalRec_FT
{
    void* module_data;                      // 0x00
};
struct FT_SizeRec_FT
{
    FT_Byte pad_0[0x38];
    FT_Size_InternalRec_FT* internal;       // 0x38
};
typedef FT_SizeRec_FT* FT_Size;

// FreeType builder funcs table: 8 function pointers, 16-byte aligned in .rdata
struct __declspec(align(16)) T1_Builder_FuncsRec_FT
{
    void* funcs[8];                         // 0x00
};

// FreeType FT_GlyphLoader_Rewind (ftgloadr.c)
static __forceinline void FT_GlyphLoader_Rewind(FT_GlyphLoader loader)
{
    FT_GlyphLoad base = &loader->base;
    FT_GlyphLoad current = &loader->current;

    base->outline.n_points = 0;
    base->outline.n_contours = 0;
    base->num_subglyphs = 0;

    *current = *base;
}

typedef int FT_Error;
typedef long FT_Long;
extern "C" int __cdecl strcmp(const char* pLeft, const char* pRight);
#pragma intrinsic(strcmp)
typedef void* FT_Pointer;
struct FT_ModuleRec_FT;
typedef FT_ModuleRec_FT* FT_Module;
// FreeType FT_Module_Class
struct FT_Module_Class_FT
{
    unsigned long module_flags;             // 0x00
    long module_size;                       // 0x04
    const char* module_name;                // 0x08
    long module_version;                    // 0x10
    long module_requires;                   // 0x14
    const void* module_interface;           // 0x18
    void* module_init;                      // 0x20
    void* module_done;                      // 0x28
    FT_Pointer (*get_interface)(FT_Module module, const char* name);   // 0x30
};
// FreeType FT_ModuleRec
struct FT_ModuleRec_FT
{
    FT_Module_Class_FT* clazz;              // 0x00
    struct FT_LibraryRec_FT* library;       // 0x08
    void* memory;                           // 0x10
};
// FreeType FT_LibraryRec, up to modules
struct FT_LibraryRec_FT
{
    void* memory;                           // 0x00
    int version_major;                      // 0x08
    int version_minor;                      // 0x0C
    int version_patch;                      // 0x10
    FT_UInt num_modules;                    // 0x14
    FT_Module modules[32];                  // 0x18
};
typedef FT_LibraryRec_FT* FT_Library;
// FreeType FT_Get_Module (ftobjs.c)
static inline FT_Module FT_Get_Module(FT_Library library, const char* module_name)
{
    FT_Module result = 0;
    FT_Module* cur;
    FT_Module* limit;

    if (!library || !module_name)
        return result;

    cur = library->modules;
    limit = cur + library->num_modules;

    for (; cur < limit; cur++)
        if (strcmp(cur[0]->clazz->module_name, module_name) == 0)
        {
            result = cur[0];
            break;
        }

    return result;
}
// FreeType ft_module_get_service (ftobjs.c)
static inline FT_Pointer ft_module_get_service(FT_Module module, const char* service_id, FT_Bool global)
{
    FT_Pointer result = 0;

    if (module)
    {
        if (module->clazz->get_interface)
            result = module->clazz->get_interface(module, service_id);

        if (global && !result)
        {
            FT_Library library = module->library;
            FT_Module* cur = library->modules;
            FT_Module* limit = cur + library->num_modules;

            for (; cur < limit; cur++)
            {
                if (cur[0] != module)
                {
                    if (cur[0]->clazz->get_interface)
                    {
                        result = cur[0]->clazz->get_interface(cur[0], service_id);
                        if (result)
                            break;
                    }
                }
            }
        }
    }

    return result;
}


// FreeType FT_ServiceDescRec
struct FT_ServiceDescRec_FT
{
    const char* serv_id;                    // 0x00
    const void* serv_data;                  // 0x08
};
typedef const FT_ServiceDescRec_FT* FT_ServiceDesc;

// FreeType ft_service_list_lookup (ftobjs.c)
static inline FT_Pointer ft_service_list_lookup(FT_ServiceDesc service_descriptors, const char* service_id)
{
    FT_Pointer result = 0;
    FT_ServiceDesc desc = service_descriptors;

    if (desc && service_id)
    {
        for (; desc->serv_id != 0; desc++)
        {
            if (strcmp(desc->serv_id, service_id) == 0)
            {
                result = (FT_Pointer)desc->serv_data;
                break;
            }
        }
    }

    return result;
}


extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
#define FT_MEM_ZERO(dest, count) memset(dest, 0, (unsigned long long)(count))
#define FT_ZERO(p) FT_MEM_ZERO(p, sizeof(*(p)))

// FreeType FT_FaceRec fields used here (num_glyphs, driver); memory comes through FT_FaceRec_FT
struct FT_FaceRec_Driver_FT
{
    FT_Long num_faces;                      // 0x00
    FT_Long face_index;                     // 0x04
    FT_Long face_flags;                     // 0x08
    FT_Long style_flags;                    // 0x0C
    FT_Long num_glyphs;                     // 0x10
    FT_Byte pad_14[0x90 - 0x14];
    FT_Module driver;                       // 0x90
};

// FreeType T1_BuilderRec (psaux.h)
struct T1_BuilderRec_FT
{
    FT_Memory memory;                       // 0x00
    FT_Face face;                           // 0x08
    FT_GlyphSlot glyph;                     // 0x10
    FT_GlyphLoader loader;                  // 0x18
    FT_Outline_FT* base;                    // 0x20
    FT_Outline_FT* current;                 // 0x28
    FT_Pos pos_x;                           // 0x30
    FT_Pos pos_y;                           // 0x34
    FT_Vector_FT left_bearing;              // 0x38
    FT_Vector_FT advance;                   // 0x40
    FT_BBox_FT bbox;                        // 0x48
    int parse_state;                        // 0x58
    FT_Bool load_points;                    // 0x5C
    FT_Bool no_recurse;                     // 0x5D
    FT_Bool metrics_only;                   // 0x5E
    void* hints_funcs;                      // 0x60
    void* hints_globals;                    // 0x68
    T1_Builder_FuncsRec_FT funcs;              // 0x70
};
typedef T1_BuilderRec_FT* T1_Builder;

// FreeType T1_Decoder_FuncsRec (psaux.h)
struct T1_Decoder_FuncsRec_FT
{
    void* init;                             // 0x00
    void* done;                             // 0x08
    void* parse_charstrings_old;            // 0x10
    void* parse_metrics;                    // 0x18
};

typedef void* PS_Blend;
typedef void* T1_Decoder_Callback;
typedef const void* FT_Service_PsCMaps;

// FreeType T1_DecoderRec (psaux.h), the fields set here
struct T1_DecoderRec_FT
{
    T1_BuilderRec_FT builder;               // 0x00
    FT_Byte pad_B0[0x658 - 0xB0];
    FT_Service_PsCMaps psnames;             // 0x658
    FT_UInt num_glyphs;                     // 0x660
    FT_Byte** glyph_names;                  // 0x668
    FT_Byte pad_670[0x6E8 - 0x670];
    PS_Blend blend;                         // 0x6E8
    int hint_mode;                          // 0x6F0
    T1_Decoder_Callback parse_callback;     // 0x6F8
    T1_Decoder_FuncsRec_FT funcs;           // 0x700
    FT_Byte pad_720[0x740 - 0x720];
};
typedef T1_DecoderRec_FT* T1_Decoder;

// FreeType t1_builder_funcs / t1_decoder_funcs (psauxmod.c)
extern const T1_Builder_FuncsRec_FT g_00000001416602E0;   // 0x00000001416602E0
// iblis: differs FreeType prototype; this unit spells the record types its own way
extern const T1_Decoder_FuncsRec_FT g_0000000141660340;   // 0x0000000141660340

// FreeType t1_builder_init (psobjs.c), inlined here
static __forceinline void t1_builder_init(T1_Builder builder, FT_Face face, FT_Size size, FT_GlyphSlot glyph, FT_Bool hinting)
{
    builder->parse_state = 0; /* T1_Parse_Start */
    builder->load_points = 1;

    builder->face = face;
    builder->glyph = glyph;
    builder->memory = face->memory;

    if (glyph)
    {
        FT_GlyphLoader loader = glyph->internal->loader;

        builder->loader = loader;
        builder->base = &loader->base.outline;
        builder->current = &loader->current.outline;
        FT_GlyphLoader_Rewind(loader);

        builder->hints_globals = size->internal->module_data;
        builder->hints_funcs = 0;

        if (hinting)
            builder->hints_funcs = glyph->internal->glyph_hints;
    }

    builder->pos_x = 0;
    builder->pos_y = 0;

    builder->left_bearing.x = 0;
    builder->left_bearing.y = 0;
    builder->advance.x = 0;
    builder->advance.y = 0;

    builder->funcs = g_00000001416602E0;
}

// FreeType t1_decoder_init (t1decode.c)
// 0x00000001409F4A20
FT_Error sub_00000001409F4A20(T1_Decoder decoder, FT_Face face, FT_Size size, FT_GlyphSlot slot, FT_Byte** glyph_names, PS_Blend blend, FT_Bool hinting, int hint_mode, T1_Decoder_Callback parse_callback)
{
    FT_ZERO(decoder);

    /* retrieve PSNames interface from list of current modules */
    {
        FT_Service_PsCMaps psnames;

        /* FT_FACE_FIND_GLOBAL_SERVICE( face, psnames, POSTSCRIPT_CMAPS ) */
        {
            FT_Module module_ = ((FT_FaceRec_Driver_FT*)face)->driver;
            FT_Pointer _tmp_;

            _tmp_ = ft_module_get_service(module_, "postscript-cmaps", 1);
            psnames = (FT_Service_PsCMaps)_tmp_;
        }
        if (!psnames)
        {
            return 7; /* Unimplemented_Feature */
        }

        decoder->psnames = psnames;
    }

    t1_builder_init(&decoder->builder, face, size, slot, hinting);

    /* decoder->buildchar and decoder->len_buildchar have to be  */
    /* initialized by the caller since we cannot know the length */
    /* of the BuildCharArray                                     */

    decoder->num_glyphs = (FT_UInt)((FT_FaceRec_Driver_FT*)face)->num_glyphs;
    decoder->glyph_names = glyph_names;
    decoder->hint_mode = hint_mode;
    decoder->blend = blend;
    decoder->parse_callback = parse_callback;

    decoder->funcs = g_0000000141660340;

    return 0;
}
