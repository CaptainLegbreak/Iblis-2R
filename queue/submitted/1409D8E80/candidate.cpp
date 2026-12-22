#include <string.h>
// FreeType FT_MemoryRec
struct FT_MemoryRec_DL;
typedef FT_MemoryRec_DL* FT_Memory_DL;
struct FT_MemoryRec_DL
{
    void* user;                                                     // 0x00
    void* (*alloc)(FT_Memory_DL memory, long size);                 // 0x08
    void (*free)(FT_Memory_DL memory, void* block);                 // 0x10
    void* (*realloc)(FT_Memory_DL memory, long cur_size, long new_size, void* block);   // 0x18
};

// FreeType FT_Module_Class, up to module_name
struct FT_Module_Class_DL
{
    unsigned long module_flags;     // 0x00
    long module_size;               // 0x04 (padded)
    const char* module_name;        // 0x08
};

struct FT_ListNodeRec_DL
{
    FT_ListNodeRec_DL* prev;        // 0x00
    FT_ListNodeRec_DL* next;        // 0x08
    void* data;                     // 0x10
};
struct FT_ListRec_DL
{
    FT_ListNodeRec_DL* head;        // 0x00
    FT_ListNodeRec_DL* tail;        // 0x08
};

// FreeType FT_DriverRec, up to faces_list
struct FT_DriverRec_DL
{
    FT_Module_Class_DL* clazz;      // 0x00 (root.clazz)
    void* library;                  // 0x08
    FT_Memory_DL memory;            // 0x10
    void* driver_clazz;             // 0x18
    FT_ListRec_DL faces_list;       // 0x20
};
typedef FT_DriverRec_DL* FT_Module_DL;

// FreeType FT_LibraryRec, up to refcount
struct FT_LibraryRec_DL
{
    FT_Memory_DL memory;            // 0x00
    int version_major;              // 0x08
    int version_minor;              // 0x0C
    int version_patch;              // 0x10
    unsigned int num_modules;       // 0x14
    FT_Module_DL modules[32];       // 0x18
    char unk118[0x158 - 0x118];
    int refcount;                   // 0x158
};

struct State_1409D8E00;
extern State_1409D8E00* g_0000000141EF7038;   // 0x0000000141EF7038

struct FT_FaceRec_DF_FT;
struct List_1409D8D60;
// FT_Done_Face
int sub_00000001409D7960(FT_FaceRec_DF_FT* face);   // 0x00000001409D7960
// FT_Remove_Module
int sub_00000001409D8D60(List_1409D8D60* library, void* module);   // 0x00000001409D8D60

// FreeType FT_Done_Library on the global library
// 0x00000001409D8E80
int sub_00000001409D8E80()
{
    FT_LibraryRec_DL* library = (FT_LibraryRec_DL*)g_0000000141EF7038;
    if (!library)
        return 0x21;

    library->refcount--;
    if (library->refcount > 0)
        return 0;

    FT_Memory_DL memory = library->memory;
    {
        unsigned int m, n;
        const char* driver_name[] = { "type42", 0 };
        for (m = 0; m < sizeof(driver_name) / sizeof(driver_name[0]); m++)
        {
            for (n = 0; n < library->num_modules; n++)
            {
                FT_Module_DL module = library->modules[n];
                const char* module_name = module->clazz->module_name;
                if (driver_name[m] && strcmp(module_name, driver_name[m]) != 0)
                    continue;
                if ((module->clazz->module_flags & 1) == 0)
                    continue;
                FT_ListRec_DL* faces = &module->faces_list;
                while (faces->head)
                    sub_00000001409D7960((FT_FaceRec_DF_FT*)faces->head->data);
            }
        }
    }
    while (library->num_modules > 0)
        sub_00000001409D8D60((List_1409D8D60*)library, library->modules[library->num_modules - 1]);
    memory->free(memory, library);
    return 0;
}
