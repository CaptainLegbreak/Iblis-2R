typedef int FT_Error;
typedef int FT_Int32;
typedef unsigned int FT_UInt32;
struct FT_FaceRec_;
typedef FT_FaceRec_* FT_Face;

// FreeType BDF_PropertyRec (ftbdf.h)
struct BDF_PropertyRec_FT
{
    int type;                               // 0x00
    union
    {
        const char* atom;
        FT_Int32 integer;
        FT_UInt32 cardinal;
    } u;                                    // 0x08
};

// FreeType FT_Get_BDF_Property
struct BDF_PropertyRec;
struct TT_FaceRec_;
typedef struct TT_FaceRec_* TT_Face;
FT_Error sub_00000001409E8370(TT_Face face, const char* property_name, BDF_PropertyRec *aprop);   // 0x00000001409E8370

// FreeType get_charset_id from the BDF CHARSET_REGISTRY / CHARSET_ENCODING atoms
// 0x00000001409E5A60
FT_Error sub_00000001409E5A60(FT_Face face, const char** acharset_encoding, const char** acharset_registry)
{
    BDF_PropertyRec_FT encoding, registry;
    FT_Error error;

    error = sub_00000001409E8370((TT_FaceRec_*)face, "CHARSET_REGISTRY", (BDF_PropertyRec*)&registry);
    if (!error)
    {
        error = sub_00000001409E8370((TT_FaceRec_*)face, "CHARSET_ENCODING", (BDF_PropertyRec*)&encoding);
        if (!error)
        {
            if (registry.type == 1 && encoding.type == 1)
            {
                *acharset_encoding = encoding.u.atom;
                *acharset_registry = registry.u.atom;
            }
            else
                error = 6;
        }
    }

    return error;
}
