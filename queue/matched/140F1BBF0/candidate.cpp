extern char g_000000014162FB10[]; // 0x000000014162FB10
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern void* g_00000001416C26B8[]; // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[]; // 0x00000001416C0F58
extern void* g_00000001416C9730[]; // 0x00000001416C9730
extern void* g_00000001416C9770[]; // 0x00000001416C9770
// non-original: volatile vptr/counter/state views retain observed individual construction stores.
struct First_140F1BBF0{const void* volatile pVtbl;volatile int n8,nC;int n10;char unknown14[4];First_140F1BBF0(){const void* pBase=g_000000014162FB10;n8=0;nC=0;pVtbl=pBase;}};
struct Second_140F1BBF0{const void* volatile pVtbl;void* p20;Second_140F1BBF0():pVtbl((char*)g_0000000141645A60){}};
struct Middle_140F1BBF0:First_140F1BBF0,Second_140F1BBF0{volatile bool b28;char unknown29[3];volatile int n2C,n30;char unknown34[0x1C];Middle_140F1BBF0(){n10=0;p20=nullptr;First_140F1BBF0::pVtbl=g_00000001416C26B8;Second_140F1BBF0::pVtbl=vt_DerivedSecond_140F396C0;n30=0;b28=false;n2C=1;}};
struct Object_140F1BBF0:Middle_140F1BBF0{void* p50;volatile int n58;char unknown5C[4];void* p60;void* p68;void* p70;void* p78;void* p80;volatile float f88;char unknown8C[4];void* p90;bool b98;char unknown99[7];void* pA0;Object_140F1BBF0();};
// 0x0000000140F1BBF0
Object_140F1BBF0::Object_140F1BBF0(){First_140F1BBF0::pVtbl=g_00000001416C9730;Second_140F1BBF0::pVtbl=g_00000001416C9770;p50=nullptr;n58=-1;p60=nullptr;p68=nullptr;p70=nullptr;p78=nullptr;p80=nullptr;f88=1.0f;p90=nullptr;b98=false;pA0=nullptr;}
