// iblis: std:c++17
#include <cstring>
// Non-original item-data name prefix;16-byte snapshot preserves the observed name before writer callbacks.
struct ItemData{char pad[0x1c];char name[16];unsigned char present;};struct Unit{int type;char pad[0xc];ItemData* data;};
void sub_00000001407CD3B0(void*,unsigned,int); // 0x00000001407CD3B0
inline unsigned Clamp(unsigned value,unsigned maximum){unsigned low=value>0?value:0;return low<maximum?low:maximum;}
// Non-original accessor boundary follows the observed complete16-byte snapshot and presence test.
inline bool SnapshotName(Unit* item,char* name){if(!item||item->type!=4||!item->data)return false;memcpy(name,item->data->name,16);return item->data->present!=0;}
// 0x0000000140279BD0
void sub_0000000140279BD0(Unit* item,void* writer,int include){if(!include)return;char name[16];bool present=SnapshotName(item,name);if(present){sub_00000001407CD3B0(writer,1,1);for(long long i=0;i<16;++i)sub_00000001407CD3B0(writer,Clamp((unsigned char)name[i],255),8);}else sub_00000001407CD3B0(writer,0,1);}
