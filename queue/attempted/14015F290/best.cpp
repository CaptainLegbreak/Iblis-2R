extern unsigned long long g_00000001419E95B8; // 0x00000001419E95B8
extern int g_00000001419E95C0; // 0x00000001419E95C0
extern float g_00000001419E95C8; // 0x00000001419E95C8
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7
char* sub_00000001400D4F90(); // 0x00000001400D4F90
bool sub_00000001400D7D30(void*,void*,void*); // 0x00000001400D7D30
void sub_000000014015EF90(); // 0x000000014015EF90
// Inferred reversible encoded selection state. Complete guarded read-only D7D30 proves incoming RDX ignored, RCX config/R8 queue consumed; canonical three-register ABI retained, no drop-table bypass.
// 0x000000014015F290
void sub_000000014015F290(void*value){auto old=g_00000001419E95B8;auto bits=reinterpret_cast<unsigned long long>(value);g_00000001419E95C8=0;g_00000001419E95B8=(bits+0xD1EB9E970517EE1Dull)^0xE0A9CE9A68C4DDF4ull;if(g_0000000141EBE4B7){g_00000001419E95C0=7;if(((old^0xE0A9CE9A68C4DDF4ull)+0x2E146168FAE811E3ull)!=bits){auto base=sub_00000001400D4F90();if(g_0000000141EBE4B7)sub_00000001400D7D30(base+0x13F4,nullptr,base+0xDF40);}}else{g_00000001419E95C0=0;if(value)g_00000001419E95C0=3;}sub_000000014015EF90();}
