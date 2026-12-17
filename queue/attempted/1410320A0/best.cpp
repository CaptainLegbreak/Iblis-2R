float*sub_000000014102A520(float*); // 0x14102A520
extern int g_0000000141D38140; // 0x141D38140
struct Handle_1410320A0{unsigned id,packed;};struct Registry_1410320A0{char pad[0x28];Handle_1410320A0**pages;};struct Entry_1410320A0{char*data;unsigned count,stride;void*pad;};struct Storage_1410320A0{char pad[0x28];Entry_1410320A0*entries;};struct World_1410320A0{char pad[0x38];Storage_1410320A0**storages;};
// non-original: inferred paged handle lookup and component-storage access; invalid storage retains native null-access contract.
// 0x1410320A0
void sub_00000001410320A0(unsigned component,Registry_1410320A0*registry,unsigned handle,World_1410320A0*world,float*out){if(handle==(unsigned)g_0000000141D38140){float value;*out=*sub_000000014102A520(&value);return;}unsigned packed=registry->pages[(unsigned long long)handle>>7][handle&127].packed;unsigned element=(unsigned short)packed,type=packed>>16;char*data=0;unsigned stride=0;if(component!=(unsigned)g_0000000141D38140){auto entry=&world->storages[type]->entries[component];if(entry->data&&(entry->stride-1)>2&&entry->count){data=entry->data;stride=entry->stride;}}*out=*(float*)(data+stride*element);}
