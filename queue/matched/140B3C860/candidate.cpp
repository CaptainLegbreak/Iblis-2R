#include "D2R/Allocator.h"
struct Object_140B40DC0;
struct Item_140B3D5B0
{
    char unk0x00[0x18];
    Object_140B40DC0* pData;                // 0x18
    char unk0x20[8];
};

struct Table_140B3D5B0
{
    int* pSlots;                            // 0x00
    Item_140B3D5B0* pItems;                 // 0x08
    char unk0x10[0x10];
    unsigned int nSlots;                    // 0x20
    unsigned int nItems;                    // 0x24
};

void sub_0000000140B3D5B0(Table_140B3D5B0*); // 0x0000000140B3D5B0

extern const char g_00000001417786F8[]; // 0x00000001417786F8
struct Object_140B3C860 {const void* pVtbl; union Storage {Table_140B3D5B0 table;struct Buffers {void* p8;void* p10;void* p18;IAllocator* p20;} buffers;} storage;};
// 0x0000000140B3C860
Object_140B3C860* sub_0000000140B3C860(Object_140B3C860* pThis,unsigned int nFlags)
{
 sub_0000000140B3D5B0(&pThis->storage.table);
 pThis->storage.buffers.p20->Free(pThis->storage.buffers.p8);
 pThis->storage.buffers.p20->Free(pThis->storage.buffers.p10);
 pThis->storage.buffers.p20->Free(pThis->storage.buffers.p18);
 pThis->pVtbl=g_00000001417786F8;
 if(nFlags&1)GetAllocator()->Free(pThis);
 return pThis;
}
