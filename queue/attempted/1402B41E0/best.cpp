#include "D2Assert.h"
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs verified initializer resultunused.
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
extern char g_0000000141D0B100[]; // 0x0000000141D0B100
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Map_140069240;void sub_0000000140069240(Map_140069240*); // 0x0000000140069240
struct Container{void*data;unsigned long long size;long long capacity;char map[16];};struct Tables{char pad[0x1460];Container*list;void*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};struct Slot{Tables*table;void*other;};extern Slot g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs Same version-table base, prefix fields positioned from this target's observed offsets.
inline void SetCapacity(Tables*table,unsigned long long required){if(required<table->capacity&&!table->notOwned){auto old=table->data;auto a=sub_0000000140BB4BD0();a->Free(old);table->data=nullptr;table->capacity=required;}}
// 0x00000001402B41E0
void sub_00000001402B41E0(unsigned char version){D2_ASSERT(version>=1&&version<=3);auto table=g_aDataTables[version].table;auto list=table->list;if(list){sub_00000001407D0100();sub_0000000140069240(reinterpret_cast<Map_140069240*>(list->map));if(list->capacity>=0){auto old=list->data;auto a=sub_0000000140BB4BD0();a->Free(old);list->data=nullptr;}reinterpret_cast<IAllocator_415AEB00*>(g_0000000141D0B100)->Free(list);table->list=nullptr;}table->size=0;SetCapacity(table,table->size);}
