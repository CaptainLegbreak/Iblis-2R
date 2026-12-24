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
// FreeType FT_Size_InternalRec
struct FT_Size_InternalRec_FT
{
    void* module_data;                      // 0x00
    int autohint_mode;                      // 0x08
    char autohint_metrics[0x1C];            // 0x0C
};
struct FT_FaceRec_NS_FT;
// FreeType FT_SizeRec
struct FT_SizeRec_NS_FT
{
    FT_FaceRec_NS_FT* face;                 // 0x00
    char generic[0x10];                     // 0x08
    char metrics[0x20];                     // 0x18
    FT_Size_InternalRec_FT* internal;       // 0x38
};
typedef FT_SizeRec_NS_FT* FT_Size;
// FreeType FT_Driver_ClassRec, up to init_size
struct FT_Driver_ClassRec_NS_FT
{
    char root[0x38];                        // 0x00 (FT_Module_Class)
    FT_Long face_object_size;               // 0x38
    FT_Long size_object_size;               // 0x3C
    FT_Long slot_object_size;               // 0x40
    void* init_face;                        // 0x48
    void* done_face;                        // 0x50
    FT_Error (*init_size)(FT_Size size);    // 0x58
};
// FreeType FT_DriverRec, up to clazz
struct FT_DriverRec_NS_FT
{
    char root[0x18];                        // 0x00 (FT_ModuleRec)
    FT_Driver_ClassRec_NS_FT* clazz;        // 0x18
};
// FreeType FT_FaceRec, only what this function uses
struct FT_FaceRec_NS_FT
{
    char unk0x00[0x90];
    FT_DriverRec_NS_FT* driver;             // 0x90
    FT_Memory memory;                       // 0x98
    char unk0xA0[0xA8 - 0xA0];
    FT_ListRec_FT sizes_list;               // 0xA8
};
typedef FT_FaceRec_NS_FT* FT_Face;

// FreeType FT_List_Add (ftutil.c)
static inline void FT_List_Add(FT_List list, FT_ListNode node)
{
    FT_ListNode before;

    if (!list || !node)
        return;

    before = list->tail;

    node->next = 0;
    node->prev = before;

    if (before)
        before->next = node;
    else
        list->head = node;

    list->tail = node;
}

// FreeType FT_New_Size (ftobjs.c)
// 0x0000000140964E30
FT_Error sub_0000000140964E30(FT_Face face, FT_Size* asize)
{
    FT_Error error;
    FT_Memory memory;
    FT_DriverRec_NS_FT* driver;
    FT_Driver_ClassRec_NS_FT* clazz;

    FT_Size size = 0;
    FT_ListNode node = 0;

    FT_Size_InternalRec_FT* internal = 0;

    if (!face)
        return 0x23;

    if (!asize)
        return 6;

    driver = face->driver;
    if (!driver)
        return 0x22;

    clazz = driver->clazz;
    memory = face->memory;

    *asize = 0;

    if (FT_ALLOC(size, clazz->size_object_size) || FT_NEW(node))
        goto Exit;

    size->face = face;

    if (FT_NEW(internal))
        goto Exit;

    size->internal = internal;

    if (clazz->init_size)
        error = clazz->init_size(size);

    if (!error)
    {
        *asize = size;
        node->data = size;
        FT_List_Add(&face->sizes_list, node);
    }

Exit:
    if (error)
    {
        FT_FREE(node);
        FT_FREE(size);
    }

    return error;
}
