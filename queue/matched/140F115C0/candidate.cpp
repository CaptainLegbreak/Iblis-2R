// Source by chat 2r-mkh0 (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// non-original: volatile initialization views preserve separate observed scalar stores and vtable-store order.

struct CRITICAL_SECTION{void* DebugInfo;long LockCount,RecursionCount;void* OwningThread;void* LockSemaphore;unsigned long long SpinCount;};
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern CRITICAL_SECTION g_0000000141D3AF88; // 0x0000000141D3AF88
struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8; // 0x0000000141CFAEF8
extern long long g_0000000141D1FD78; // 0x0000000141D1FD78
extern long long g_0000000141D1FDA0; // 0x0000000141D1FDA0
struct ClassInfo;
ClassInfo* sub_0000000140F11240(char* pObject);   // 0x0000000140F11240
void sub_000000014077DE40(void*,void*,void*,void*); // 0x000000014077DE40
void sub_0000000140F022D0(char* pObject);   // 0x0000000140F022D0
extern const char g_00000001416C85C0[]; // 0x00000001416C85C0
struct Object_140F115C0{const void*volatile pVtbl;volatile int n8,nC,n10;volatile short n14;char unknown16[2];volatile int n18;char unknown1C[0x38-0x1C];void* p38;void* p40;void* p48;void* p50;void*p58;Object_140F115C0();};
// 0x0000000140F115C0
Object_140F115C0::Object_140F115C0(){EnterCriticalSection(&g_0000000141D3AF88);bool active=g_0000000141CFAEF8!=nullptr;LeaveCriticalSection(&g_0000000141D3AF88);if(active){void* callback=(void*)g_0000000141D1FD78;if(!callback)callback=((void*)sub_0000000140F11240((char*)this));sub_000000014077DE40(nullptr,callback,(void*)g_0000000141D1FDA0,this);}sub_0000000140F022D0((char*)this);n8=0;nC=0;n18=0;pVtbl=g_00000001416C85C0;n10=0;n14=0;p38=nullptr;p40=nullptr;p48=nullptr;p58=nullptr;}
