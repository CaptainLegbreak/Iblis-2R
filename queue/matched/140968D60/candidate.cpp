typedef int FT_Error;
typedef int FT_Int32;
typedef unsigned int FT_UInt;
struct FT_FaceRec_;
typedef FT_FaceRec_* FT_Face;

// FreeType FT_GlyphSlotRec (only face)
struct FT_GlyphSlotRec_FT
{
    void* library;                          // 0x00
    FT_Face face;                           // 0x08
};
typedef FT_GlyphSlotRec_FT* FT_GlyphSlot;
typedef FT_GlyphSlotRec_FT* CFF_GlyphSlot;

// FreeType FT_SizeRec (only face)
struct FT_SizeRec_FT
{
    FT_Face face;                           // 0x00
};
typedef FT_SizeRec_FT* FT_Size;
typedef FT_SizeRec_FT* CFF_Size;

// FreeType cff_slot_load (cffgload.c)
FT_Error sub_0000000140969CF0(CFF_GlyphSlot glyph, CFF_Size size, FT_UInt glyph_index, FT_Int32 load_flags);   // 0x0000000140969CF0

// FreeType cff_glyph_load (cffdrivr.c)
// 0x0000000140968D60
FT_Error sub_0000000140968D60(FT_GlyphSlot cffslot, FT_Size cffsize, FT_UInt glyph_index, FT_Int32 load_flags)
{
    FT_Error error;
    CFF_GlyphSlot slot = (CFF_GlyphSlot)cffslot;
    CFF_Size size = (CFF_Size)cffsize;

    if (!slot)
        return 0x25; /* Invalid_Slot_Handle */

    /* check whether we want a scaled outline or bitmap */
    if (!size)
        load_flags |= 0x1 | 0x2; /* FT_LOAD_NO_SCALE | FT_LOAD_NO_HINTING */

    /* reset the size object if necessary */
    if (load_flags & 0x1)
        size = 0;

    if (size)
    {
        /* these two objects must have the same parent */
        if (cffsize->face != cffslot->face)
            return 0x23; /* Invalid_Face_Handle */
    }

    /* now load the glyph outline if necessary */
    error = sub_0000000140969CF0(slot, size, glyph_index, load_flags);

    /* force drop-out mode to 2 - irrelevant now */
    /* slot->root.outline.dropout_mode = 2; */

    return error;
}
