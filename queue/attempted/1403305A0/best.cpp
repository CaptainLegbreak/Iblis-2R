// Full primary D2Game Items.cpp3685 GetGroundRemovalTime, plus actual
// D2Common Items quality/type/socket and StatsEx value getter inline boundaries.
#include "D2Assert.h"
struct StatList;struct Record_1400F94C0;struct StatRecord;
struct ItemData{unsigned quality;};
struct Unit{int type,id;char gap8[8];ItemData*itemData;char gap18[0x88-0x18];StatList*stats;char gap90[0x1BD-0x90];unsigned char version;};
struct Game{char gap[0x170];unsigned frame;};
struct Record_14025BCE0{char data[0x1C0];};
unsigned char sub_000000014026FDA0(Unit*); // 0x000000014026FDA0
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
int sub_0000000140273980(Unit*,int); // 0x0000000140273980
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x0000000140250F10
// iblis: differs same opaque current item/record objects, observed fields/ABI unchanged.
__forceinline int Quality(Unit*u){auto data=(u&&u->type==4&&u->itemData)?u->itemData:nullptr;if(data)return data->quality;return 2;}
__forceinline unsigned Type(Unit*u){D2_ASSERT(u);if(u->type!=4)return 0;auto record=sub_000000014025BCE0(u->version,(unsigned)u->id);return record?*reinterpret_cast<unsigned short*>(record->data+0x12E):0;}
__forceinline int Value(unsigned char version,StatList*stats,int stat,unsigned short layer){if(!stats)return 0;auto record=sub_00000001400F94C0(version,stat);if(!record)return 0;return sub_0000000140250F10(stats,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
__forceinline int UnitValue(Unit*u,int stat,unsigned short layer){D2_ASSERT(u);return Value(u->version,u->stats,stat,layer);}
// 0x00000001403305A0
int sub_00000001403305A0(Game*g,Unit*u){
 if(sub_000000014026FDA0(u))return 0;
 // Equivalent current explicit quality switch; modern qualities5..9 retain same primary high-quality duration.
 switch(Quality(u)){case 4:return g->frame+30000;case 5:case 6:case 7:case 8:case 9:return g->frame+45000;}
 if(Type(u)==4){if(UnitValue(u,14,0)>10000)return g->frame+45000;return g->frame+15000;}
 if(sub_0000000140273980(u,53))return g->frame+30000;
 return g->frame+15000;
}
