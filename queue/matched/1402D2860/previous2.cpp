// Primary Codex ITEMMODS_PropertyFunc14 marker0065F590, ItemMods.cpp2270; fixed propertytable14163D760 index14 identifies this function. Actual dimensions/flag helpers inlined from Items.cpp1183/831.
struct ItemData {char pad[0x18];unsigned flags;};
struct Unit {int type;int classId;char pad08[8];ItemData* data;char pad18[0x1A5];unsigned char tableIndex;};
struct Property{int id,layer,min,max;};
struct Record_14025BCE0 {char pad[0x11E];unsigned char width,height;};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
unsigned char sub_0000000140272940(Unit*); // 0x0000000140272940
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
void sub_0000000140254410(Unit* p,int stat,int value,unsigned short layer);   // 0x0000000140254410
inline void Dimensions(Unit* item,unsigned char* width,unsigned char* height){if(item&&item->type==4){if(auto r=sub_000000014025BCE0(item->tableIndex,item->classId)){*width=r->width;*height=r->height;}}}
inline void SetFlag(Unit* item,unsigned flag){if(item&&item->type==4&&item->data)item->data->flags|=flag;}
#define MINIMUM(a,b) ((a)<(b)?(a):(b))
#define MAXIMUM(a,b) ((a)>(b)?(a):(b))
// 0x00000001402D2860
int sub_00000001402D2860(unsigned char version,int type,Unit* unit,Unit* item,const Property* property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit* target){
 if(!property)return 0;if(!item||item->type!=4)return 0;
 int limit=6;unsigned char width=0,height=0;Dimensions(item,&width,&height);const int area=width*height;limit=MINIMUM(limit,area);if(limit<=0)return 0;
 limit=MINIMUM(limit,sub_0000000140272940(item));int sockets=value;if(sockets<=0){sockets=sub_00000001402D1030(item,property->min,property->max);if(sockets<=0)sockets=property->layer;}
 sockets=MINIMUM(MAXIMUM(sockets,1),limit);if(sockets<=0)return 0;SetFlag(item,0x800);sub_0000000140254410(item, 194, sockets, 0);return sockets;
}
