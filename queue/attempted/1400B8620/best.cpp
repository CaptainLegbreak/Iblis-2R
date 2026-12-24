using U64=unsigned long long;
struct Linked_140067150{char aData[0x128];};
Linked_140067150*sub_0000000140067150(unsigned char,int); // 0x140067150
struct Record{char data[12];};
extern Record g_00000001418E5F00[16]; // 0x1418E5F00
extern Record g_00000001418E5FC0[16]; // 0x1418E5FC0
extern Record g_00000001418E5F48; // 0x1418E5F48
extern Record g_00000001418E5F54; // 0x1418E5F54
extern int g_0000000141578EC0[]; // 0x141578EC0
struct Unit{unsigned type;int classId;unsigned id;int mode;char gap10[0x1ad];unsigned char version;};
// non-original address-only12B result views preserve the native signed mode index without adding a lower guard; special symbols are observed aliases inside the same table.
// 0x1400B8620
Record*sub_00000001400B8620(Unit*u){if(!u||u->type!=1)return nullptr;long long mode=u->mode;if((int)mode>=16)return nullptr;if(u->classId==243||u->classId==333){if((int)mode==11)return &g_00000001418E5F48;}else if(u->classId==543||u->classId==544||u->classId==570){if((int)mode==10)return &g_00000001418E5F54;}auto record=sub_0000000140067150(u->version,u->classId);if(!record)return nullptr;unsigned flags=(unsigned char)record->aData[0x104+(mode>>3)];if(flags&(unsigned char)g_0000000141578EC0[mode&7])return reinterpret_cast<Record*>((U64)g_00000001418E5F00+(long long)mode*12);return reinterpret_cast<Record*>((U64)g_00000001418E5FC0+U64((unsigned)u->mode)*12);}
