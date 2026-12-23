extern char g_000000014171B3F0[]; // 0x000000014171B3F0
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern void* g_00000001417AFCB8[]; // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[]; // 0x00000001417AE598
extern void* g_00000001417B6D50[]; // 0x00000001417B6D50
extern void* g_00000001417B6D70[]; // 0x00000001417B6D70
// non-original: volatile vptr/counter/state views retain observed individual construction stores.
struct First_140F9FF20{const void* volatile pVtbl;volatile int n8,nC;int n10;char unknown14[4];First_140F9FF20(){const void* pBase=g_000000014171B3F0;n8=0;nC=0;pVtbl=pBase;}};
struct Second_140F9FF20{const void* volatile pVtbl;void* p20;Second_140F9FF20():pVtbl((char*)g_00000001417320E0){}};
struct Middle_140F9FF20:First_140F9FF20,Second_140F9FF20{volatile bool b28;char unknown29[3];volatile int n2C,n30;char unknown34[0x1C];Middle_140F9FF20(){n10=0;p20=nullptr;First_140F9FF20::pVtbl=g_00000001417AFCB8;Second_140F9FF20::pVtbl=vt_DerivedSecond_140FBD990;n30=0;b28=false;n2C=1;}};
struct Object_140F9FF20:Middle_140F9FF20{void* p50;volatile int n58;char unknown5C[4];void* p60;void* p68;void* p70;void* p78;void* p80;volatile float f88;char unknown8C[4];void* p90;bool b98;char unknown99[7];void* pA0;Object_140F9FF20();};
// 0x0000000140F9FF20
Object_140F9FF20::Object_140F9FF20(){First_140F9FF20::pVtbl=g_00000001417B6D50;Second_140F9FF20::pVtbl=g_00000001417B6D70;p50=nullptr;n58=-1;p60=nullptr;p68=nullptr;p70=nullptr;p78=nullptr;p80=nullptr;f88=1.0f;p90=nullptr;b98=false;pA0=nullptr;}
