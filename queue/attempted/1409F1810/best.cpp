typedef unsigned char FT_Byte;
typedef int FT_Int;
typedef int FT_Error;
typedef long FT_Long;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef unsigned long long FT_Offset;
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/ftrealloc.h"

// FreeType PS_Table_FuncsRec (psaux.h)
struct PS_Table_FuncsRec_FT
{
    void* init;                             // 0x00
    void* done;                             // 0x08
    void* add;                              // 0x10
    void* release;                          // 0x18
};

// FreeType PS_TableRec (psaux.h)
struct PS_TableRec_FT
{
    FT_Byte* block;                         // 0x00
    FT_Offset cursor;                       // 0x08
    FT_Offset capacity;                     // 0x10
    FT_ULong init;                          // 0x18
    FT_Int max_elems;                       // 0x1C
    FT_Int num_elems;                       // 0x20
    FT_Byte** elements;                     // 0x28
    FT_UInt* lengths;                       // 0x30
    FT_Memory memory;                       // 0x38
    PS_Table_FuncsRec_FT funcs;             // 0x40
};
typedef PS_TableRec_FT* PS_Table;

// FreeType ps_table_funcs (psauxmod.c)
extern const PS_Table_FuncsRec_FT g_0000000141660320;   // 0x0000000141660320

// FreeType ps_table_new (psobjs.c)
// 0x00000001409F1810
FT_Error sub_00000001409F1810(PS_Table table, FT_Int count, FT_Memory memory)
{
    FT_Error error;

    table->memory = memory;
    if (FT_NEW_ARRAY(table->elements, count) ||
        FT_NEW_ARRAY(table->lengths, count))
        goto Exit;

    table->max_elems = count;
    table->init = 0xDEADBEEFUL;
    table->num_elems = 0;
    table->block = 0;
    table->capacity = 0;
    table->cursor = 0;

    *(PS_Table_FuncsRec_FT*)&table->funcs = g_0000000141660320;

Exit:
    if (error)
        FT_FREE(table->elements);

    return error;
}
