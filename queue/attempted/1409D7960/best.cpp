typedef int FT_Int;
typedef int FT_Error;
#include "/home/claude/scripts/ft/ftmem.h"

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
// FreeType FT_DriverRec, up to faces_list
struct FT_DriverRec_DF_FT
{
    void* module_clazz;                     // 0x00 (root.clazz)
    void* library;                          // 0x08 (root.library)
    FT_Memory memory;                       // 0x10 (root.memory)
    void* clazz;                            // 0x18
    FT_ListRec_FT faces_list;               // 0x20
};
typedef FT_DriverRec_DF_FT* FT_Driver;
// FreeType FT_Face_InternalRec, up to refcount
struct FT_Face_InternalRec_DF_FT
{
    char unk0x00[0x58];
    FT_Int refcount;                        // 0x58
};
// FreeType FT_FaceRec, only what this function uses
struct FT_FaceRec_DF_FT
{
    char unk0x00[0x90];
    FT_Driver driver;                       // 0x90
    char unk0x98[0xD0 - 0x98];
    FT_Face_InternalRec_DF_FT* internal;    // 0xD0
};
typedef FT_FaceRec_DF_FT* FT_Face;

void sub_00000001409D7210(FT_Memory memory, FT_Face face, FT_Driver driver);   // 0x00000001409D7210

// FreeType FT_List_Find / FT_List_Remove (ftutil.c)
static inline FT_ListNode FT_List_Find(FT_List list, void* data)
{
    FT_ListNode cur;

    if (!list)
        return 0;

    cur = list->head;
    while (cur)
    {
        if (cur->data == data)
            return cur;

        cur = cur->next;
    }

    return 0;
}
static inline void FT_List_Remove(FT_List list, FT_ListNode node)
{
    FT_ListNode before, after;

    if (!list || !node)
        return;

    before = node->prev;
    after = node->next;

    if (before)
        before->next = after;
    else
        list->head = after;

    if (after)
        after->prev = before;
    else
        list->tail = before;
}

// FreeType FT_Done_Face (ftobjs.c)
// 0x00000001409D7960
FT_Error sub_00000001409D7960(FT_Face face)
{
    FT_Error error;
    FT_Driver driver;
    FT_Memory memory;
    FT_ListNode node;

    error = 0x23;
    if (face && face->driver)
    {
        face->internal->refcount--;
        if (face->internal->refcount > 0)
            error = 0;
        else
        {
            driver = face->driver;
            memory = driver->memory;

            node = FT_List_Find(&driver->faces_list, face);
            if (node)
            {
                FT_List_Remove(&driver->faces_list, node);
                FT_FREE(node);

                sub_00000001409D7210(memory, face, driver);
                error = 0;
            }
        }
    }

    return error;
}
