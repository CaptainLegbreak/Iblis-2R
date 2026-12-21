typedef unsigned char FT_Bool;
typedef short FT_Short;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Pos;
typedef int FT_Error;

#define FT_PIX_FLOOR(x) ((x) & ~63)
#define FT_PIX_ROUND(x) FT_PIX_FLOOR((x) + 32)

// FreeType FT_Size_RequestRec
struct FT_Size_RequestRec_FT
{
    int type;                               // 0x00
    FT_Long width;                          // 0x04
    FT_Long height;                         // 0x08
    FT_UInt horiResolution;                 // 0x0C
    FT_UInt vertResolution;                 // 0x10
};
typedef FT_Size_RequestRec_FT* FT_Size_Request;
// FreeType FT_Bitmap_Size
struct FT_Bitmap_Size_FT
{
    FT_Short height;                        // 0x00
    FT_Short width;                         // 0x02
    FT_Pos size;                            // 0x04
    FT_Pos x_ppem;                          // 0x08
    FT_Pos y_ppem;                          // 0x0C
};
// FreeType FT_FaceRec, only what this function uses
struct FT_FaceRec_MS_FT
{
    FT_Long num_faces;                      // 0x00
    FT_Long face_index;                     // 0x04
    FT_Long face_flags;                     // 0x08
    char unk0x0C[0x28 - 0xC];
    FT_Int num_fixed_sizes;                 // 0x28
    FT_Bitmap_Size_FT* available_sizes;     // 0x30
};
typedef FT_FaceRec_MS_FT* FT_Face;

#define FT_REQUEST_WIDTH(req) ((req)->horiResolution ? ((req)->width * (FT_Pos)(req)->horiResolution + 36) / 72 : (req)->width)
#define FT_REQUEST_HEIGHT(req) ((req)->vertResolution ? ((req)->height * (FT_Pos)(req)->vertResolution + 36) / 72 : (req)->height)

// FreeType FT_Match_Size (ftobjs.c). Every caller passes ignore_width 0, which the whole-program
// optimizer folded into the body, so that argument is never read.
// 0x00000001409D7BE0
FT_Error sub_00000001409D7BE0(FT_Face face, FT_Size_Request req, FT_Bool ignore_width, FT_ULong* size_index)
{
    FT_Int i;
    FT_Long w, h;

    (void)ignore_width;

    if (!(face->face_flags & 2))
        return 0x23;

    if (req->type != 0)
        return 7;

    w = FT_REQUEST_WIDTH(req);
    h = FT_REQUEST_HEIGHT(req);

    if (req->width && !req->height)
        h = w;
    else if (!req->width && req->height)
        w = h;

    w = FT_PIX_ROUND(w);
    h = FT_PIX_ROUND(h);

    if (!w || !h)
        return 0x17;

    for (i = 0; i < face->num_fixed_sizes; i++)
    {
        FT_Bitmap_Size_FT* bsize = face->available_sizes + i;

        if (h != FT_PIX_ROUND(bsize->y_ppem))
            continue;

        if (w == FT_PIX_ROUND(bsize->x_ppem))
        {
            if (size_index)
                *size_index = (FT_ULong)i;

            return 0;
        }
    }

    return 0x17;
}
