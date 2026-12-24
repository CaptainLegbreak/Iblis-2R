struct Map_1400932B0;
extern void* g_0000000141E076B0; // 0x0000000141E076B0
extern int g_PlayerIndex; // 0x0000000141DD2314
extern char g_0000000141E99E90[]; // 0x0000000141E99E90
unsigned char sub_00000001400932B0(const Map_1400932B0*,unsigned long long); // 0x00000001400932B0
void sub_0000000140135760(); // 0x0000000140135760
void sub_00000001415222E0(); // 0x00000001415222E0
struct Table_1401DB770;
bool sub_00000001401DB770(Table_1401DB770* pTables, unsigned int nTable);   // 0x00000001401DB770
struct sub_00000001401B1240_Object;
void sub_0000000140604100(sub_00000001401B1240_Object*); // 0x0000000140604100
extern "C" int atexit(void(*)());
struct Init2244C0{Init2244C0(){sub_0000000140135760();atexit(sub_00000001415222E0);}};
struct Widget2244C0{void** vptr;char p[0x62A];bool flag;};
// Non-original minimal widget/initializer model. Initialization and registered global destructor are actual observed calls.
// 0x00000001401E0870
void sub_00000001401E0870(Widget2244C0* self){sub_0000000140604100((sub_00000001401B1240_Object*)self);((void(*)(Widget2244C0*))self->vptr[28])(self);static Init2244C0 init;if(sub_00000001401DB770((Table_1401DB770*)g_0000000141E99E90, g_PlayerIndex)&&!sub_00000001400932B0((const Map_1400932B0*)g_0000000141E076B0,0x182055e62062653ULL))self->flag=true;else self->flag=false;}
