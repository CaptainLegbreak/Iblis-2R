
extern char g_000000014162FB10[]; // 0x000000014162FB10
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern void* g_00000001416C26B8[]; // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[]; // 0x00000001416C0F58
extern void* g_00000001416C97A0[];   // 0x00000001416C97A0
extern void* g_00000001416C9778[];   // 0x00000001416C9778
// non-original: volatile vptr/counter/state views retain observed individual construction stores.
struct First_140F1DE70{const void* volatile pVtbl;volatile int n8,nC;int n10;char unknown14[4];First_140F1DE70(){const void* pBase=g_000000014162FB10;n8=0;nC=0;pVtbl=pBase;}};
struct Second_140F1DE70{const void* volatile pVtbl;void* p20;Second_140F1DE70():pVtbl((char*)g_0000000141645A60){}};
struct Middle_140F1DE70:First_140F1DE70,Second_140F1DE70{volatile bool b28;char unknown29[3];volatile int n2C,n30;char unknown34[0x1C];Middle_140F1DE70(){n10=0;p20=nullptr;First_140F1DE70::pVtbl=g_00000001416C26B8;Second_140F1DE70::pVtbl=vt_DerivedSecond_140F396C0;n30=0;b28=false;n2C=1;}};
struct Object_140F1DE70:Middle_140F1DE70{void* p50;volatile int n58;char unknown5C[4];void* p60;void* p68;volatile float f70;char unknown74[4];void* p78;bool b80;char unknown81[7];void* p88;char unknown90[8];void* p98;int nA0;bool bA4;Object_140F1DE70();};
// 0x0000000140F1DE70
Object_140F1DE70::Object_140F1DE70(){First_140F1DE70::pVtbl=(const char*)g_00000001416C97A0;Second_140F1DE70::pVtbl=(const char*)g_00000001416C9778;p50=nullptr;n58=-1;p60=nullptr;p68=nullptr;f70=1.0f;p78=nullptr;b80=false;p88=nullptr;p98=nullptr;nA0=0;bA4=false;}
