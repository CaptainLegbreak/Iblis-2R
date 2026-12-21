typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef int FT_Error;
typedef long FT_Long;
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/ftrealloc.h"
#define FT_REALLOC(ptr, cursz, newsz) FT_MEM_SET_ERROR((ptr) = (decltype(ptr))ft_mem_realloc(memory, 1, (FT_Long)(cursz), (FT_Long)(newsz), (ptr), &error))
#define FT_LONG_MAX 0x7FFFFFFFL
#define CF2_SET_ERROR(error, e) ((error) && *(error) == 0 ? *(error) = (e) : 0)

// FreeType CF2_ArrStackRec (psarrst.h)
struct CF2_ArrStackRec_FT
{
    FT_Memory memory;                       // 0x00
    FT_Error* error;                        // 0x08
    size_t sizeItem;                        // 0x10
    size_t allocated;                       // 0x18
    size_t chunk;                           // 0x20
    size_t count;                           // 0x28
    size_t totalSize;                       // 0x30
    void* ptr;                              // 0x38
};
typedef CF2_ArrStackRec_FT* CF2_ArrStack;

// FreeType cf2_arrstack_setNumElements (psarrst.c)
// 0x00000001409F4F90
FT_Bool sub_00000001409F4F90(CF2_ArrStack arrstack, size_t numElements)
{
    {
        FT_Error error = 0;                 /* for FT_REALLOC */
        FT_Memory memory = arrstack->memory; /* for FT_REALLOC */

        size_t newSize = numElements * arrstack->sizeItem;

        if (numElements > FT_LONG_MAX / arrstack->sizeItem)
            goto exit;

        if (!FT_REALLOC(arrstack->ptr, arrstack->totalSize, newSize))
        {
            arrstack->allocated = numElements;
            arrstack->totalSize = newSize;

            if (arrstack->count > numElements)
            {
                /* we truncated the list! */
                CF2_SET_ERROR(arrstack->error, 0x82); /* Stack_Overflow */
                arrstack->count = numElements;
                return 0;
            }

            return 1; /* success */
        }
    }

exit:
    /* if there's not already an error, store this one */
    CF2_SET_ERROR(arrstack->error, 0x40); /* Out_Of_Memory */

    return 0;
}
