#include <new>
struct Unit;
struct Grid { void* unknown0; void* unknown8; unsigned char width,height; char gap[6];Unit** items;};
struct Array {Grid* data;size_t size,capacity;};
struct Inventory {char unknown[0x20];Array grids;};
struct Info {unsigned char width,height;};
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
void sub_000000014028B320(Array*,size_t); // 0x000000014028B320
struct Allocator_140285100;
struct AllocatorVTable {void* slot0;void* (*Allocate)(Allocator_140285100*,size_t,size_t);};
struct Allocator_140285100 {AllocatorVTable* vtable;};
extern Allocator_140285100 g_0000000141D0B100; // 0x0000000141D0B100
// iblis: differs this unit's own view of the types; same registers and sizes
__forceinline void Init(Grid* grid,const Info* info){
 grid->width=info->width;grid->height=info->height;
 sub_00000001407D0100();
 size_t count=(size_t)grid->width*grid->height;
 grid->items=new(g_0000000141D0B100.vtable->Allocate(&g_0000000141D0B100,count*sizeof(Unit*),8)) Unit*[count]();
}
// D2MOO MIT D2Inventory.cpp INVENTORY_GetGrid; retail32-byte grid and24-byte container adaptation.
// Existing93847 caller-vote pair identifies a different body; this is GetGrid itself, not body-slot lookup.
// 0x0000000140285100
Grid* sub_0000000140285100(Inventory* inventory,size_t index,const Info* info){
 if(inventory->grids.size>index){
  auto* grid=inventory->grids.data+index;
  if (!(info))
{
    if(!grid->items)return nullptr;
}
else {
   auto value = grid->items;
if(!value)Init(grid,info);
   if(grid->width!=info->width||grid->height!=info->height)return nullptr;
  }
  return grid;
 }
 if(!info)return nullptr;
 auto* array=&inventory->grids;
 sub_000000014028B320(array,index+1);
 auto* grid=array->data+array->size-1;
 Init((array->data+array->size-1),info);
 return grid;
}
