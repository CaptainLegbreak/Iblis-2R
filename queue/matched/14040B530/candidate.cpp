// Non-original layer-search view; unsignedshort return makes the observed partial16-bit count updates and AX return meaningful.
struct StatList;struct Record_1400DD5D0{char p[0x144];};struct StatRecord;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int BaseStat(StatList*,int,StatRecord*); // 0x000000014020BB00
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E3E0
__forceinline int Stat(unsigned char version,StatList* list,int id,unsigned short layer){if(!list)return 0;auto rec=sub_00000001400DD5D0(version,id);if(!rec)return 0;return BaseStat(list,(id<<16)+layer,(StatRecord*)rec);}
// 0x000000014040B530
unsigned short sub_000000014040B530(unsigned char version,StatList* list,int type,int value){int base=Stat(version,list,84,0);unsigned short count=(unsigned short)Stat(version,list,355,0);for(unsigned short layer=count;layer;layer+=0xffff){if(base==type){if(Stat(version,list,84,layer)!=value)continue;return 0;}else{if(list)STATLIST_SetStatValue(version,list,84,0,layer);count+=0xffff;}}return count+1;}

