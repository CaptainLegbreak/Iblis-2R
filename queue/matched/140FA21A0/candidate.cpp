
extern char g_000000014171B3F0[]; // 0x000000014171B3F0
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern void* g_00000001417AFCB8[]; // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[]; // 0x00000001417AE598
extern void* g_00000001417B6DA8[];   // 0x00000001417B6DA8
extern void* g_00000001417B6D78[];   // 0x00000001417B6D78
// non-original: volatile vptr/counter/state views retain observed individual construction stores.
struct First_140FA21A0{const void* volatile pVtbl;volatile int n8,nC;int n10;char unknown14[4];First_140FA21A0(){const void* pBase=g_000000014171B3F0;n8=0;nC=0;pVtbl=pBase;}};
struct Second_140FA21A0{const void* volatile pVtbl;void* p20;Second_140FA21A0():pVtbl((char*)g_00000001417320E0){}};
struct Middle_140FA21A0:First_140FA21A0,Second_140FA21A0{volatile bool b28;char unknown29[3];volatile int n2C,n30;char unknown34[0x1C];Middle_140FA21A0(){n10=0;p20=nullptr;First_140FA21A0::pVtbl=g_00000001417AFCB8;Second_140FA21A0::pVtbl=vt_DerivedSecond_140FBD990;n30=0;b28=false;n2C=1;}};
struct Object_140FA21A0:Middle_140FA21A0{void* p50;volatile int n58;char unknown5C[4];void* p60;void* p68;volatile float f70;char unknown74[4];void* p78;bool b80;char unknown81[7];void* p88;char unknown90[8];void* p98;int nA0;bool bA4;Object_140FA21A0();};
// 0x0000000140FA21A0
Object_140FA21A0::Object_140FA21A0(){First_140FA21A0::pVtbl=(const char*)g_00000001417B6DA8;Second_140FA21A0::pVtbl=(const char*)g_00000001417B6D78;p50=nullptr;n58=-1;p60=nullptr;p68=nullptr;f70=1.0f;p78=nullptr;b80=false;p88=nullptr;p98=nullptr;nA0=0;bA4=false;}
