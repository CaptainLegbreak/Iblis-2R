#include <new>
struct Unit;
struct Grid { void* unknown0; void* unknown8; unsigned char width,height; char gap[6];Unit** items;};
struct Array {Grid* data;size_t size,capacity;};
struct Inventory {char unknown[0x20];Array grids;};
struct Info {unsigned char width,height;};
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
void sub_00000001402442F0(Array*,size_t); // 0x00000001402442F0
struct IAllocator_415AEB00;
struct AllocatorVTable {void* slot0;void* (*Allocate)(IAllocator_415AEB00*,size_t,size_t);};
struct IAllocator_415AEB00 {AllocatorVTable* vtable;};
extern IAllocator_415AEB00 allocator; // 0x0000000141C1BEE0
__forceinline void Init(Grid* grid,const Info* info){
 grid->width=info->width;grid->height=info->height;
 sub_000000014075F1C0();
 size_t count=(size_t)grid->width*grid->height;
 grid->items=new(allocator.vtable->Allocate(&allocator,count*sizeof(Unit*),8)) Unit*[count]();
}
// D2MOO MIT D2Inventory.cpp INVENTORY_GetGrid; retail32-byte grid and24-byte container adaptation.
// Existing93847 caller-vote pair identifies a different body; this is GetGrid itself, not body-slot lookup.
// 0x000000014023E110
Grid* INVENTORY_GetGrid(Inventory* inventory,size_t index,const Info* info){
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
 sub_00000001402442F0(array,index+1);
 auto* grid=array->data+array->size-1;
 Init((array->data+array->size-1),info);
 return grid;
}
