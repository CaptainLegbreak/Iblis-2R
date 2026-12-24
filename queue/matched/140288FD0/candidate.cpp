// Primary Codex ITEMMODS_PropertyFunc14 marker0065F590, ItemMods.cpp2270; fixed propertytable14163D760 index14 identifies this function. Actual dimensions/flag helpers inlined from Items.cpp1183/831.
struct ItemData {char pad[0x18];unsigned flags;};
struct Unit {int type;int classId;char pad08[8];ItemData* data;char pad18[0x1A5];unsigned char tableIndex;};
struct Property{int id,layer,min,max;};
struct Record_140214DE0 {char pad[0x11E];unsigned char width,height;};
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
unsigned char sub_000000014022BC50(Unit*); // 0x000000014022BC50
int sub_0000000140287710(void*,int,int); // 0x0000000140287710
void STATLIST_SetUnitStat(Unit* p,int stat,int value,unsigned short layer);   // 0x000000014020E5D0
inline void Dimensions(Unit* item,unsigned char* width,unsigned char* height){if(item&&item->type==4){if(auto r=sub_0000000140214DE0(item->tableIndex,item->classId)){*width=r->width;*height=r->height;}}}
inline void SetFlag(Unit* item,unsigned flag){if(item&&item->type==4&&item->data)item->data->flags|=flag;}
#define MINIMUM(a,b) ((a)<(b)?(a):(b))
#define MAXIMUM(a,b) ((a)>(b)?(a):(b))
// 0x0000000140288FD0
int sub_0000000140288FD0(unsigned char version,int type,Unit* unit,Unit* item,const Property* property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit* target){
 if(!property)return 0;if(!item||item->type!=4)return 0;
 int limit=6;unsigned char width=0,height=0;Dimensions(item,&width,&height);const int area=width*height;limit=MINIMUM(limit,area);if(limit<=0)return 0;
 limit=MINIMUM(limit,sub_000000014022BC50(item));int sockets=value;if(sockets<=0){sockets=sub_0000000140287710(item,property->min,property->max);if(sockets<=0)sockets=property->layer;}
 sockets=MINIMUM(MAXIMUM(sockets,1),limit);if(sockets<=0)return 0;SetFlag(item,0x800);STATLIST_SetUnitStat(item, 194, sockets, 0);return sockets;
}
