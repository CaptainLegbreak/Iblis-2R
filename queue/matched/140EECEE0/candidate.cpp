// non-original: volatile initialization views preserve separate observed scalar stores and vtable-store order.

struct CRITICAL_SECTION{void* DebugInfo;long LockCount,RecursionCount;void* OwningThread;void* LockSemaphore;unsigned long long SpinCount;};
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern CRITICAL_SECTION g_0000000141D3AF88; // 0x0000000141D3AF88
struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8; // 0x0000000141CFAEF8
extern long long g_0000000141D1FBE0; // 0x0000000141D1FBE0
extern long long g_0000000141D1FBF0; // 0x0000000141D1FBF0
struct ClassInfo;
ClassInfo* sub_0000000140EECC20(char* pObject);   // 0x0000000140EECC20
void sub_000000014077DE40(void*,void*,void*,void*); // 0x000000014077DE40
extern const char g_00000001416C40F8[]; // 0x00000001416C40F8
struct Object_140EECEE0{const void*volatile pVtbl;volatile int n8,nC,n10;volatile short n14;char unknown16[2];volatile int n18;char unknown1C[0x38-0x1C];void* p38;void* p40;void* p48;void* p50;char unknown58[8];void* p60;void* p68;Object_140EECEE0();};
// 0x0000000140EECEE0
Object_140EECEE0::Object_140EECEE0(){EnterCriticalSection(&g_0000000141D3AF88);bool active=g_0000000141CFAEF8!=nullptr;LeaveCriticalSection(&g_0000000141D3AF88);if(active){void* callback=(void*)g_0000000141D1FBE0;if(!callback)callback=((void*)sub_0000000140EECC20((char*)this));sub_000000014077DE40(nullptr,callback,(void*)g_0000000141D1FBF0,this);}n8=0;nC=0;n18=0;n10=0;n14=0;pVtbl=g_00000001416C40F8;p38=nullptr;p40=nullptr;p48=nullptr;p50=nullptr;p60=nullptr;p68=nullptr;}
