#include "D2R/Allocator.h"
struct Object_140AC6E00;
struct Item_140AC35F0
{
    char unk0x00[0x18];
    Object_140AC6E00* pData;                // 0x18
    char unk0x20[8];
};

struct Table_140AC35F0
{
    int* pSlots;                            // 0x00
    Item_140AC35F0* pItems;                 // 0x08
    char unk0x10[0x10];
    unsigned int nSlots;                    // 0x20
    unsigned int nItems;                    // 0x24
};

void sub_0000000140AC35F0(Table_140AC35F0*); // 0x0000000140AC35F0

extern const char g_000000014168B3A0[]; // 0x000000014168B3A0
struct Object_140AC28A0 {const void* pVtbl; union Storage {Table_140AC35F0 table;struct Buffers {void* p8;void* p10;void* p18;IAllocator* p20;} buffers;} storage;};
// 0x0000000140AC28A0
Object_140AC28A0* sub_0000000140AC28A0(Object_140AC28A0* pThis,unsigned int nFlags)
{
 sub_0000000140AC35F0(&pThis->storage.table);
 pThis->storage.buffers.p20->Free(pThis->storage.buffers.p8);
 pThis->storage.buffers.p20->Free(pThis->storage.buffers.p10);
 pThis->storage.buffers.p20->Free(pThis->storage.buffers.p18);
 pThis->pVtbl=g_000000014168B3A0;
 if(nFlags&1)GetAllocator()->Free(pThis);
 return pThis;
}
