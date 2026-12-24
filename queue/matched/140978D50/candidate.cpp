typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef unsigned long FT_ULong;
typedef long FT_Long;
typedef int FT_Error;

#define FT_BYTE_(p, i) (((const FT_Byte*)(p))[(i)])
#define FT_BYTE_U16(p, i, s) ((unsigned short)(FT_BYTE_(p, i)) << (s))
#define FT_BYTE_U32(p, i, s) ((FT_UInt32)(FT_BYTE_(p, i)) << (s))
#define FT_PEEK_SHORT(p) ((short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_PEEK_USHORT(p) ((unsigned short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_PEEK_ULONG(p) ((FT_UInt32)(FT_BYTE_U32(p, 0, 24) | FT_BYTE_U32(p, 1, 16) | FT_BYTE_U32(p, 2, 8) | FT_BYTE_U32(p, 3, 0)))
#define FT_NEXT_SHORT(buffer) ((short)(buffer += 2, FT_PEEK_SHORT(buffer - 2)))
#define FT_NEXT_USHORT(buffer) ((unsigned short)(buffer += 2, FT_PEEK_USHORT(buffer - 2)))
#define FT_NEXT_ULONG(buffer) ((unsigned long)(buffer += 4, FT_PEEK_ULONG(buffer - 4)))


// FreeType FT_FaceRec, up to num_glyphs
struct FT_FaceRec_FT
{
    FT_Long num_faces;                      // 0x00
    FT_Long face_index;                     // 0x04
    FT_Long face_flags;                     // 0x08
    FT_Long style_flags;                    // 0x0C
    FT_Long num_glyphs;                     // 0x10
};
// FreeType TT_CMapRec: FT_CMapRec (charmap, clazz), then the table data
struct TT_CMapRec_FT
{
    FT_FaceRec_FT* face;                    // 0x00
    int encoding;                           // 0x08
    unsigned short platform_id;             // 0x0C
    unsigned short encoding_id;             // 0x0E
    void* clazz;                            // 0x10
    FT_Byte* data;                          // 0x18
    int flags;                              // 0x20
};
// FreeType TT_CMap12Rec (also used for format 13)
struct TT_CMap12Rec_FT
{
    TT_CMapRec_FT cmap;                     // 0x00
    FT_Bool valid;                          // 0x28
    FT_ULong cur_charcode;                  // 0x2C
    FT_UInt cur_gindex;                     // 0x30
    FT_ULong cur_group;                     // 0x34
    FT_ULong num_groups;                    // 0x38
};
typedef int FT_Int;
// FreeType TT_FaceRec, only the cmap table fields
struct TT_FaceRec_FT
{
    FT_FaceRec_FT root;                     // 0x000
    char unk0x014[0x290 - 0x14];
    FT_Byte* cmap_table;                    // 0x290
    FT_ULong cmap_size;                     // 0x298
};
// FreeType TT_CMap4Rec
struct TT_CMap4Rec_FT
{
    TT_CMapRec_FT cmap;                     // 0x00
    FT_UInt32 cur_charcode;                 // 0x28
    FT_UInt cur_gindex;                     // 0x2C
    FT_UInt num_ranges;                     // 0x30
    FT_UInt cur_range;                      // 0x34
    FT_UInt cur_start;                      // 0x38
    FT_UInt cur_end;                        // 0x3C
    FT_Int cur_delta;                       // 0x40
    FT_Byte* cur_values;                    // 0x48
};

#define FT_PEEK_UOFF3(p) ((FT_UInt32)(FT_BYTE_U32(p, 0, 16) | FT_BYTE_U32(p, 1, 8) | FT_BYTE_U32(p, 2, 0)))
#define FT_NEXT_UOFF3(buffer) ((unsigned long)(buffer += 3, FT_PEEK_UOFF3(buffer - 3)))
#define FT_NEXT_BYTE(buffer) ((unsigned char)*buffer++)
#define TT_PEEK_ULONG FT_PEEK_ULONG
#define TT_PEEK_USHORT FT_PEEK_USHORT
#define TT_NEXT_UINT24 FT_NEXT_UOFF3

typedef TT_CMapRec_FT* TT_CMap;
#define TT_NEXT_ULONG FT_NEXT_ULONG
// FreeType tt_cmap14_find_variant / char_map_def_binary / char_map_nondef_binary (ttcmap.c)
FT_Byte* sub_0000000140978A60(FT_Byte* base, FT_UInt32 variantCode);   // 0x0000000140978A60
// iblis: differs FreeType prototype; this unit spells the record types its own way
FT_UInt sub_0000000140978920(FT_Byte* base, FT_UInt32 char_code);   // 0x0000000140978920
FT_UInt sub_00000001409789C0(FT_Byte* base, FT_UInt32 char_code);   // 0x00000001409789C0
// iblis: differs FreeType prototype; this unit spells the record types its own way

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


// FreeType TT_CMap14Rec (ttcmap.c)
struct TT_CMap14Rec_FT
{
    TT_CMapRec_FT cmap;                     // 0x00
    FT_ULong num_selectors;                 // 0x28
    FT_UInt32 max_results;                  // 0x2C
    FT_UInt32* results;                     // 0x30
    FT_Memory memory;                       // 0x38
};
typedef TT_CMap14Rec_FT* TT_CMap14;


// FreeType tt_cmap14_ensure (ttcmap.c)
FT_Error sub_00000001409784B0(TT_CMap14 cmap, FT_UInt32 num_results, FT_Memory memory);   // 0x00000001409784B0
// iblis: differs FreeType prototype; this unit spells the record types its own way

// FreeType tt_cmap14_char_variants (ttcmap.c)
// 0x0000000140978D50
FT_UInt32* sub_0000000140978D50(TT_CMap cmap, FT_Memory memory, FT_UInt32 charCode)
{
    TT_CMap14 cmap14 = (TT_CMap14)cmap;
    FT_UInt32 count = cmap14->num_selectors;
    FT_Byte* p = cmap->data + 10;
    FT_UInt32* q;

    if (sub_00000001409784B0(cmap14, (count + 1), memory))
        return 0;

    for (q = cmap14->results; count > 0; count--)
    {
        FT_UInt32 varSel = TT_NEXT_UINT24(p);
        FT_ULong defOff = TT_NEXT_ULONG(p);
        FT_ULong nondefOff = TT_NEXT_ULONG(p);

        if ((defOff != 0 &&
             sub_0000000140978920(cmap->data + defOff,
                                  charCode)) ||
            (nondefOff != 0 &&
             sub_00000001409789C0(cmap->data + nondefOff,
                                  charCode) != 0))
        {
            q[0] = varSel;
            q++;
        }
    }
    q[0] = 0;

    return cmap14->results;
}
