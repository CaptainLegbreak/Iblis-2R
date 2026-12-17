struct Unit;
using Callback=void(*)(Unit*,unsigned,unsigned);
extern const unsigned char g_00000001416184CC[4]; // 0x1416184CC
extern Callback g_0000000141626440[256]; // 0x141626440
struct MonsterData{char prefix[0x1a];unsigned char flags;char gap1b[5];unsigned char codes[9];};struct Unit{unsigned type;char gap4[12];MonsterData*data;};
inline const unsigned char*Codes(MonsterData*data){return data?data->codes:nullptr;}
inline bool Unique(Unit*u){auto data=u->data;if(!data)return 0;return (unsigned char)(data->flags>>3)&1;}
// non-original physical callback table ABI retains observed RCX/EDX/R8 setup; no result consumed. Header4 and data9 code ranges are native bounds.
// 0x1401A8310
void sub_00000001401A8310(Unit*u){if(!u)return;if(u->type==1){auto data=u->data;auto codes=Codes(data);if(codes&&codes[0]){unsigned unique=Unique(u);for(unsigned i=0;i<4;++i){unsigned id=g_00000001416184CC[i];auto callback=g_0000000141626440[id];if(callback)callback(u,id,unique);}for(int i=0;i<9;++i){unsigned id=codes[i];auto callback=g_0000000141626440[id];if(callback)callback(u,id,unique);}}}}
