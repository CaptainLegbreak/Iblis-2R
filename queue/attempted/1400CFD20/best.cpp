using U64=unsigned long long;
struct Linked_14006CB50{char aData[0x128];};
Linked_14006CB50*sub_000000014006CB50(unsigned char,int); // 0x14006CB50
struct Record{char data[12];};
extern Record g_00000001419D4EE0[16]; // 0x1419D4EE0
extern Record g_00000001419D4FA0[16]; // 0x1419D4FA0
extern Record g_00000001419D4F28; // 0x1419D4F28
extern Record g_00000001419D4F34; // 0x1419D4F34
extern int g_000000014165ABB0[]; // 0x14165ABB0
struct Unit{unsigned type;int classId;unsigned id;int mode;char gap10[0x1ad];unsigned char version;};
// non-original address-only12B result views preserve the native signed mode index without adding a lower guard; special symbols are observed aliases inside the same table.
// 0x1400CFD20
Record*sub_00000001400CFD20(Unit*u){if(!u||u->type!=1)return nullptr;long long mode=u->mode;if((int)mode>=16)return nullptr;if(u->classId==243||u->classId==333){if((int)mode==11)return &g_00000001419D4F28;}else if(u->classId==543||u->classId==544||u->classId==570){if((int)mode==10)return &g_00000001419D4F34;}auto record=sub_000000014006CB50(u->version,u->classId);if(!record)return nullptr;unsigned flags=(unsigned char)record->aData[0x104+(mode>>3)];if(flags&(unsigned char)g_000000014165ABB0[mode&7])return reinterpret_cast<Record*>((U64)g_00000001419D4EE0+(long long)mode*12);return reinterpret_cast<Record*>((U64)g_00000001419D4FA0+U64((unsigned)u->mode)*12);}
