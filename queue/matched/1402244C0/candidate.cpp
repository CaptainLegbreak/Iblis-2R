struct Map_1400A3BB0;
extern void* g_0000000141EF6918; // 0x0000000141EF6918
extern int g_PlayerIndex; // 0x0000000141EBE5EC
extern char g_0000000141F892A0[]; // 0x0000000141F892A0
unsigned char sub_00000001400A3BB0(const Map_1400A3BB0*,unsigned long long); // 0x00000001400A3BB0
void sub_00000001401619A0(); // 0x00000001401619A0
void sub_00000001415B0A60(); // 0x00000001415B0A60
struct Table_14021EEC0;
bool sub_000000014021EEC0(Table_14021EEC0* pTables, unsigned int nTable);   // 0x000000014021EEC0
struct sub_00000001401F3A40_Object;
void sub_00000001406739B0(sub_00000001401F3A40_Object*); // 0x00000001406739B0
extern "C" int atexit(void(*)());
struct Init2244C0{Init2244C0(){sub_00000001401619A0();atexit(sub_00000001415B0A60);}};
struct Widget2244C0{void** vptr;char p[0x62A];bool flag;};
// Non-original minimal widget/initializer model. Initialization and registered global destructor are actual observed calls.
// 0x00000001402244C0
void sub_00000001402244C0(Widget2244C0* self){sub_00000001406739B0((sub_00000001401F3A40_Object*)self);((void(*)(Widget2244C0*))self->vptr[28])(self);static Init2244C0 init;if(sub_000000014021EEC0((Table_14021EEC0*)g_0000000141F892A0, g_PlayerIndex)&&!sub_00000001400A3BB0((const Map_1400A3BB0*)g_0000000141EF6918,0x182055e62062653ULL))self->flag=true;else self->flag=false;}
