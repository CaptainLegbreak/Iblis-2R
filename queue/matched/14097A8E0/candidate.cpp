typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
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


// FreeType TT_NameRec
struct TT_NameRec_FT
{
    FT_UShort platformID;                   // 0x00
    FT_UShort encodingID;                   // 0x02
    FT_UShort languageID;                   // 0x04
    FT_UShort nameID;                       // 0x06
    FT_UShort stringLength;                 // 0x08
    FT_ULong stringOffset;                  // 0x0C
    FT_Byte* string;                        // 0x10
};
// FreeType TT_LangTagRec
struct TT_LangTagRec_FT
{
    FT_UShort stringLength;                 // 0x00
    FT_ULong stringOffset;                  // 0x04
    FT_Byte* string;                        // 0x08
};
// FreeType TT_NameTableRec
struct TT_NameTableRec_FT
{
    FT_UShort format;                       // 0x00
    FT_UInt numNameRecords;                 // 0x04
    FT_UInt storageOffset;                  // 0x08
    TT_NameRec_FT* names;                   // 0x10
    FT_UInt numLangTagRecords;              // 0x18
    TT_LangTagRec_FT* langTags;             // 0x20
    void* stream;                           // 0x28
};
// FreeType FT_ModuleRec (memory at 0x10), the root of FT_DriverRec
struct FT_DriverRec_FT
{
    void* clazz;                            // 0x00
    void* library;                          // 0x08
    FT_Memory memory;                       // 0x10
};
// FreeType TT_FaceRec, only what this function uses
struct TT_FaceRec_Name_FT
{
    char unk0x000[0x90];
    FT_DriverRec_FT* driver;                // 0x090
    char unk0x098[0x1D8 - 0x98];
    TT_NameTableRec_FT name_table;          // 0x1D8
};

// FreeType tt_face_free_name
// 0x000000014097A8E0
void sub_000000014097A8E0(TT_FaceRec_Name_FT* face)
{
    FT_Memory memory = face->driver->memory;
    TT_NameTableRec_FT* table = &face->name_table;

    if (table->names)
    {
        TT_NameRec_FT* entry = table->names;
        TT_NameRec_FT* limit = entry + table->numNameRecords;

        for (; entry < limit; entry++)
            FT_FREE(entry->string);

        FT_FREE(table->names);
    }

    if (table->langTags)
    {
        TT_LangTagRec_FT* entry = table->langTags;
        TT_LangTagRec_FT* limit = entry + table->numLangTagRecords;

        for (; entry < limit; entry++)
            FT_FREE(entry->string);

        FT_FREE(table->langTags);
    }

    table->numNameRecords = 0;
    table->numLangTagRecords = 0;
    table->format = 0;
    table->storageOffset = 0;
}
