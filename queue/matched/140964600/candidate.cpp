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


typedef void (*FT_Generic_Finalizer)(void* object);
// FreeType FT_Generic
struct FT_Generic_FT
{
    void* data;                             // 0x00
    FT_Generic_Finalizer finalizer;         // 0x08
};
// FreeType FT_ListNodeRec / FT_ListRec
struct FT_ListNodeRec_FT
{
    FT_ListNodeRec_FT* prev;                // 0x00
    FT_ListNodeRec_FT* next;                // 0x08
    void* data;                             // 0x10
};
typedef FT_ListNodeRec_FT* FT_ListNode;
struct FT_ListRec_FT
{
    FT_ListNode head;                       // 0x00
    FT_ListNode tail;                       // 0x08
};
typedef FT_ListRec_FT* FT_List;
typedef void (*FT_List_Destructor)(FT_Memory memory, void* data, void* user);
// FreeType FT_StreamRec, only close and memory
struct FT_StreamRec_DF_FT
{
    char unk0x00[0x28];
    void (*close)(FT_StreamRec_DF_FT* stream);   // 0x28
    FT_Memory memory;                       // 0x30
};
typedef FT_StreamRec_DF_FT* FT_Stream;
struct FT_FaceRec_DF2_FT;
// FreeType FT_Driver_ClassRec, up to done_face
struct FT_Driver_ClassRec_DF_FT
{
    char root[0x50];                        // 0x00
    void (*done_face)(FT_FaceRec_DF2_FT* face);   // 0x50
};
// FreeType FT_DriverRec, up to clazz
struct FT_DriverRec_DF2_FT
{
    void* module_clazz;                     // 0x00 (root.clazz)
    void* library;                          // 0x08 (root.library)
    FT_Memory memory;                       // 0x10 (root.memory)
    FT_Driver_ClassRec_DF_FT* clazz;        // 0x18
};
typedef FT_DriverRec_DF2_FT* FT_Driver;
// FreeType FT_GlyphSlotRec, only what this function uses
struct FT_GlyphSlotRec_DF_FT
{
    void* library;                          // 0x00
    FT_FaceRec_DF2_FT* face;                // 0x08
    FT_GlyphSlotRec_DF_FT* next;            // 0x10
    unsigned int glyph_index;               // 0x18
    FT_Generic_FT generic;                  // 0x20
};
typedef FT_GlyphSlotRec_DF_FT* FT_GlyphSlot;
// FreeType FT_FaceRec, only what this function uses
struct FT_FaceRec_DF2_FT
{
    FT_Long num_faces;                      // 0x00
    FT_Long face_index;                     // 0x04
    FT_Long face_flags;                     // 0x08
    char unk0x0C[0x48 - 0xC];
    FT_Generic_FT generic;                  // 0x48
    char unk0x58[0x78 - 0x58];
    FT_GlyphSlot glyph;                     // 0x78
    void* size;                             // 0x80
    void* charmap;                          // 0x88
    FT_Driver driver;                       // 0x90
    FT_Memory memory;                       // 0x98
    FT_Stream stream;                       // 0xA0
    FT_ListRec_FT sizes_list;               // 0xA8
    FT_Generic_FT autohint;                 // 0xB8
    void* extensions;                       // 0xC8
    void* internal;                         // 0xD0
};
typedef FT_FaceRec_DF2_FT* FT_Face;

void sub_0000000140963B30(FT_GlyphSlot slot);   // 0x0000000140963B30
// iblis: differs FreeType ft_glyphslot_done takes this same slot. The caller models next at 0x10 and generic at 0x20, the callee models internal at 0xF0.
void sub_00000001409644D0(FT_Memory memory, void* size, void* driver);   // 0x00000001409644D0
// iblis: differs FreeType destroy_size, passed to FT_List_Finalize as its FT_List_Destructor
void sub_0000000140964540(FT_Face face, FT_Memory memory);   // 0x0000000140964540
// iblis: differs FreeType destroy_charmaps, called with the face and its memory

// FreeType FT_Done_GlyphSlot (ftobjs.c)
static inline void FT_Done_GlyphSlot(FT_GlyphSlot slot)
{
    if (slot)
    {
        FT_Driver driver = slot->face->driver;
        FT_Memory memory = driver->memory;
        FT_GlyphSlot prev;
        FT_GlyphSlot cur;

        prev = 0;
        cur = slot->face->glyph;

        while (cur)
        {
            if (cur == slot)
            {
                if (!prev)
                    slot->face->glyph = cur->next;
                else
                    prev->next = cur->next;

                if (slot->generic.finalizer)
                    slot->generic.finalizer(slot);

                sub_0000000140963B30(slot);
                FT_FREE(slot);
                break;
            }
            prev = cur;
            cur = cur->next;
        }
    }
}
// FreeType FT_List_Finalize (ftutil.c)
static inline void FT_List_Finalize(FT_List list, FT_List_Destructor destroy, FT_Memory memory, void* user)
{
    FT_ListNode cur;

    if (!list || !memory)
        return;

    cur = list->head;
    while (cur)
    {
        FT_ListNode next = cur->next;
        void* data = cur->data;

        if (destroy)
            destroy(memory, data, user);

        FT_FREE(cur);
        cur = next;
    }

    list->head = 0;
    list->tail = 0;
}
// FreeType FT_Stream_Close / FT_Stream_Free (ftstream.c, ftobjs.c)
static inline void FT_Stream_Close(FT_Stream stream)
{
    if (stream && stream->close)
        stream->close(stream);
}
static inline void FT_Stream_Free(FT_Stream stream, FT_Int external)
{
    if (stream)
    {
        FT_Memory memory = stream->memory;

        FT_Stream_Close(stream);

        if (!external)
            FT_FREE(stream);
    }
}

// FreeType destroy_face (ftobjs.c)
// 0x0000000140964600
void sub_0000000140964600(FT_Memory memory, FT_Face face, FT_Driver driver)
{
    FT_Driver_ClassRec_DF_FT* clazz = driver->clazz;

    if (face->autohint.finalizer)
        face->autohint.finalizer(face->autohint.data);

    while (face->glyph)
        FT_Done_GlyphSlot(face->glyph);

    FT_List_Finalize(&face->sizes_list, (FT_List_Destructor)sub_00000001409644D0, memory, driver);
    face->size = 0;

    if (face->generic.finalizer)
        face->generic.finalizer(face);

    sub_0000000140964540(face, memory);

    if (clazz->done_face)
        clazz->done_face(face);

    FT_Stream_Free(face->stream, (face->face_flags & 0x400) != 0);

    face->stream = 0;

    if (face->internal)
    {
        FT_FREE(face->internal);
    }
    FT_FREE(face);
}
