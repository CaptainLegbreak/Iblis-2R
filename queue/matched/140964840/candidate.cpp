typedef unsigned char FT_Bool;
typedef int FT_Int;
typedef long FT_Long;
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

#define FT_NEW(ptr) FT_ALLOC(ptr, sizeof(*(ptr)))

struct FT_StreamRec_OF;
typedef FT_StreamRec_OF* FT_Stream;
struct FT_Parameter_FT
{
    unsigned long tag;
    void* data;
};
typedef FT_Parameter_FT FT_Parameter;
// FreeType FT_Face_InternalRec
struct FT_Face_InternalRec_FT
{
    char unk0x00[0x54];
    FT_Int random_seed;                     // 0x54
    char unk0x58[0x8];
};
struct FT_DriverRec_OF_FT;
// FreeType FT_FaceRec, only what this function uses
struct FT_FaceRec_OF_FT
{
    long num_faces;                         // 0x00
    long face_index;                        // 0x04
    long face_flags;                        // 0x08
    char unk0x0C[0x90 - 0xC];
    FT_DriverRec_OF_FT* driver;             // 0x90
    FT_Memory memory;                       // 0x98
    FT_Stream stream;                       // 0xA0
    char unk0xA8[0xD0 - 0xA8];
    FT_Face_InternalRec_FT* internal;       // 0xD0
};
typedef FT_FaceRec_OF_FT* FT_Face;
// FreeType FT_Driver_ClassRec, up to done_face
struct FT_Driver_ClassRec_OF_FT
{
    char root[0x38];                        // 0x00 (FT_Module_Class)
    FT_Long face_object_size;               // 0x38
    FT_Long size_object_size;               // 0x3C
    FT_Long slot_object_size;               // 0x40
    FT_Error (*init_face)(FT_Stream stream, FT_Face face, FT_Int typeface_index, FT_Int num_params, FT_Parameter* parameters);   // 0x48
    void (*done_face)(FT_Face face);        // 0x50
};
// FreeType FT_DriverRec, up to clazz
struct FT_DriverRec_OF_FT
{
    void* module_clazz;                     // 0x00 (root.clazz)
    void* library;                          // 0x08 (root.library)
    FT_Memory memory;                       // 0x10 (root.memory)
    FT_Driver_ClassRec_OF_FT* clazz;        // 0x18
};
typedef FT_DriverRec_OF_FT* FT_Driver;

void sub_0000000140964540(FT_Face face, FT_Memory memory);   // 0x0000000140964540
// iblis: differs FreeType destroy_charmaps, called with the face and its memory
int sub_00000001409647C0(FT_Face face);   // 0x00000001409647C0
// iblis: differs FreeType find_unicode_charmap; this unit names the face record FT_FaceRec_OF_FT

// FreeType open_face (ftobjs.c). Every caller opens face index 0, which the whole-program optimizer
// folded into the init_face call, so face_index is never read.
// 0x0000000140964840
FT_Error sub_0000000140964840(FT_Driver driver, FT_Stream* astream, FT_Bool external_stream, FT_Long face_index, FT_Int num_params, FT_Parameter* params, FT_Face* aface)
{
    FT_Memory memory;
    FT_Driver_ClassRec_OF_FT* clazz;
    FT_Face face = 0;
    FT_Face_InternalRec_FT* internal = 0;

    FT_Error error, error2;

    (void)face_index;

    clazz = driver->clazz;
    memory = driver->memory;

    if (FT_ALLOC(face, clazz->face_object_size))
        goto Fail;

    face->stream = *astream;
    face->driver = driver;
    face->memory = memory;

    if (external_stream)
        face->face_flags |= 0x400;

    if (FT_NEW(internal))
        goto Fail;

    face->internal = internal;

    face->internal->random_seed = -1;

    if (clazz->init_face)
        error = clazz->init_face(*astream, face, 0, num_params, params);
    *astream = face->stream;
    if (error)
        goto Fail;

    error2 = sub_00000001409647C0(face);

    if (error2 && (error2 & 0xFF) != 0x26)
    {
        error = error2;
        goto Fail;
    }

    *aface = face;

Fail:
    if (error)
    {
        sub_0000000140964540(face, memory);
        if (clazz->done_face)
            clazz->done_face(face);
        FT_FREE(internal);
        FT_FREE(face);
        *aface = 0;
    }

    return error;
}
