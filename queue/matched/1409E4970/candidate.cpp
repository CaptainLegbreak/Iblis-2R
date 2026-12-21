typedef int FT_Error;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef char FT_String;
typedef void* FT_Pointer;
struct FT_FaceRec_;
typedef FT_FaceRec_* FT_Face;
struct TT_FaceRec_;
typedef TT_FaceRec_* TT_Face;

// FreeType tt_face_get_ps_name (ttpost.c)
FT_Error sub_00000001409EE600(TT_Face face, FT_UInt idx, FT_String** PSname);   // 0x00000001409EE600
// iblis: differs FreeType tt_face_get_ps_name returns its FT_Error and takes the glyph index and name out-pointer

// FreeType ft_mem_strcpyn (ftutil.c)
static __forceinline FT_Int ft_mem_strcpyn(char* dst, const char* src, FT_ULong size)
{
    while (size > 1 && *src != 0)
    {
        *dst++ = *src++;
        size--;
    }

    *dst = 0;  /* always zero-terminate */

    return *src != 0;
}
#define FT_STRCPYN(dst, src, size) ft_mem_strcpyn((char*)dst, (const char*)(src), (FT_ULong)(size))

// FreeType sfnt_get_glyph_name (sfdriver.c)
// 0x00000001409E4970
FT_Error sub_00000001409E4970(FT_Face face, FT_UInt glyph_index, FT_Pointer buffer, FT_UInt buffer_max)
{
    FT_String* gname;
    FT_Error error;

    error = sub_00000001409EE600((TT_Face)face, glyph_index, &gname);
    if (!error)
        FT_STRCPYN(buffer, gname, buffer_max);

    return error;
}
