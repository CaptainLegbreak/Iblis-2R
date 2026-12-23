#include "D2R/Allocator.h"
// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.

struct sub_000000014073F6D0_Object;
sub_000000014073F6D0_Object* sub_000000014073F6D0(sub_000000014073F6D0_Object* m);   // 0x000000014073F6D0

struct Message_140721E60
{
    char pad00[0x10];
    unsigned int dwHasBits;                         // 0x10
    char pad14[0x58 - 0x14];
    sub_000000014073F6D0_Object* pSubMessage;       // 0x58
};

// 0x0000000140721E60
sub_000000014073F6D0_Object* sub_0000000140721E60(Message_140721E60* pThis)
{
    pThis->dwHasBits |= 0x40;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
        pThis->pSubMessage = pMemory ? sub_000000014073F6D0((sub_000000014073F6D0_Object*)pMemory) : nullptr;
    }
    return pThis->pSubMessage;
}
