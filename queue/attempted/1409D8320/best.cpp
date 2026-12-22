// FreeType's FT_Request_Size, with FT_Select_Size inlined.
typedef int FT_Int;
typedef unsigned char FT_Bool;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;

struct FT_Size_RequestRec_FT
{
    int type;                               // 0x00
    FT_Long width;                          // 0x04
    FT_Long height;                         // 0x08
    unsigned int horiResolution;            // 0x0C
    unsigned int vertResolution;            // 0x10
};
typedef FT_Size_RequestRec_FT* FT_Size_Request;

struct FT_SizeRec_FT;
struct FT_Size_InternalRec_FT
{
    char unk0x00[0x10];
    long autohint_x_scale;                  // 0x10 (autohint_metrics.x_scale)
};
struct FT_SizeRec_FT
{
    char unk0x00[0x38];
    FT_Size_InternalRec_FT* internal;       // 0x38
};
typedef FT_Error (*FT_Size_RequestFunc_FT)(FT_SizeRec_FT* size, FT_Size_Request req);
typedef FT_Error (*FT_Size_SelectFunc_FT)(FT_SizeRec_FT* size, FT_ULong size_index);
struct FT_Driver_ClassRec_FT
{
    char unk0x00[0x98];
    FT_Size_RequestFunc_FT request_size;    // 0x98
    FT_Size_SelectFunc_FT select_size;      // 0xA0
};
struct FT_DriverRec_FT
{
    char unk0x00[0x18];
    FT_Driver_ClassRec_FT* clazz;           // 0x18
};
struct FT_FaceRec_FT
{
    FT_Long num_faces;                      // 0x00
    FT_Long face_index;                     // 0x04
    FT_Long face_flags;                     // 0x08
    char unk0x0C[0x28 - 0xC];
    FT_Int num_fixed_sizes;                 // 0x28
    char unk0x2C[0x80 - 0x2C];
    FT_SizeRec_FT* size;                    // 0x80
    char unk0x88[8];
    FT_DriverRec_FT* driver;                // 0x90
};
typedef FT_FaceRec_FT* FT_Face;

#define FT_IS_SCALABLE(face) ((face)->face_flags & (1L << 0))
#define FT_HAS_FIXED_SIZES(face) ((face)->face_flags & (1L << 1))

FT_Error sub_00000001409D7BE0(FT_Face face, FT_Size_Request req, FT_Bool ignore_width, FT_ULong* size_index);   // 0x00000001409D7BE0
// iblis: differs FT_Match_Size, declared with FreeType's own types for this unit's face view
void sub_00000001409D7DC0(FT_Face face, FT_ULong strike_index);   // 0x00000001409D7DC0
// iblis: differs FT_Select_Metrics, declared with FreeType's own types for this unit's face view
void sub_00000001409D7F00(FT_Face face, FT_Size_Request req);   // 0x00000001409D7F00

static __forceinline FT_Error FT_Select_Size_FT(FT_Face face, FT_Int strike_index)
{
    FT_Driver_ClassRec_FT* clazz;
    if (strike_index < 0 || strike_index >= face->num_fixed_sizes)
        return 6;
    clazz = face->driver->clazz;
    if (clazz->select_size)
        return clazz->select_size(face->size, (FT_ULong)strike_index);
    sub_00000001409D7DC0(face, (FT_ULong)strike_index);
    return 0;
}

// non-original: the third parameter stands for the r8 the original leaves untouched before FT_Match_Size, whose
// ignore_width LTCG folded to 0 there
// 0x00000001409D8320
FT_Error sub_00000001409D8320(FT_Face face, FT_Size_Request req, FT_Bool ignore_width)
{
    FT_Error error = 0;
    FT_Driver_ClassRec_FT* clazz;
    FT_ULong strike_index;

    if (!face)
        return 0x23;
    if (!req || req->width < 0 || req->height < 0 || req->type >= 5)
        return 6;

    face->size->internal->autohint_x_scale = 0;
    clazz = face->driver->clazz;
    if (clazz->request_size)
    {
        error = clazz->request_size(face->size, req);
    }
    else if (!FT_IS_SCALABLE(face) && FT_HAS_FIXED_SIZES(face))
    {
        error = sub_00000001409D7BE0(face, req, ignore_width, &strike_index);
        if (error)
            return error;
        return FT_Select_Size_FT(face, (FT_Int)strike_index);
    }
    else
    {
        sub_00000001409D7F00(face, req);
        return 0;
    }
    return error;
}
