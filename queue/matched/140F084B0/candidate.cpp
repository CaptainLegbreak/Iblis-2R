// non-original: volatile initialization views preserve separate observed scalar stores and vtable-store order.

struct CRITICAL_SECTION{void* DebugInfo;long LockCount,RecursionCount;void* OwningThread;void* LockSemaphore;unsigned long long SpinCount;};
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern CRITICAL_SECTION g_0000000141D3AF88; // 0x0000000141D3AF88
struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8; // 0x0000000141CFAEF8
extern long long g_0000000141D1FCF0; // 0x0000000141D1FCF0
extern long long g_0000000141D1FD80; // 0x0000000141D1FD80
struct ClassInfo;
ClassInfo* sub_0000000140F081A0(char* pObject);   // 0x0000000140F081A0
void sub_000000014077DE40(void*,void*,void*,void*); // 0x000000014077DE40
extern const char g_00000001416C84F0[]; // 0x00000001416C84F0
struct Object_140F084B0{const void*volatile pVtbl;volatile int n8,nC,n10;volatile short n14;char gap16[2];volatile int n18;char gap1c[0x38-0x1c];void*p38,*p40,*p48,*p50;int n58;char gap5c[0xb0-0x5c];int nb0;Object_140F084B0();};
// 0x140F084B0
Object_140F084B0::Object_140F084B0(){EnterCriticalSection(&g_0000000141D3AF88);bool active=g_0000000141CFAEF8!=nullptr;LeaveCriticalSection(&g_0000000141D3AF88);if(active){void*callback=(void*)g_0000000141D1FCF0;if(!callback)callback=((void*)sub_0000000140F081A0((char*)this));sub_000000014077DE40(nullptr,callback,(void*)g_0000000141D1FD80,this);}n8=0;nC=0;n18=0;n10=0;n14=0;pVtbl=g_00000001416C84F0;p38=0;p40=0;p48=0;p50=0;n58=0;nb0=0;}
