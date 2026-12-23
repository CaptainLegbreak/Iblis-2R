// non-original: volatile initialization views preserve separate observed scalar stores and vtable-store order.

struct CRITICAL_SECTION{void* DebugInfo;long LockCount,RecursionCount;void* OwningThread;void* LockSemaphore;unsigned long long SpinCount;};
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern CRITICAL_SECTION g_0000000141E2A238; // 0x0000000141E2A238
struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108; // 0x0000000141DEA108
extern long long g_0000000141E0EF48; // 0x0000000141E0EF48
extern long long g_0000000141E0EFD0; // 0x0000000141E0EFD0
struct ClassInfo;
ClassInfo* sub_0000000140F8C4D0(char* pObject);   // 0x0000000140F8C4D0
void sub_00000001407EEF60(void*,void*,void*,void*); // 0x00000001407EEF60
extern const char g_00000001417B5AE0[]; // 0x00000001417B5AE0
struct Object_140F8C7E0{const void*volatile pVtbl;volatile int n8,nC,n10;volatile short n14;char gap16[2];volatile int n18;char gap1c[0x38-0x1c];void*p38,*p40,*p48,*p50;int n58;char gap5c[0xb0-0x5c];int nb0;Object_140F8C7E0();};
// 0x140F8C7E0
Object_140F8C7E0::Object_140F8C7E0(){EnterCriticalSection(&g_0000000141E2A238);bool active=g_0000000141DEA108!=nullptr;LeaveCriticalSection(&g_0000000141E2A238);if(active){void*callback=(void*)g_0000000141E0EF48;if(!callback)callback=((void*)sub_0000000140F8C4D0((char*)this));sub_00000001407EEF60(nullptr,callback,(void*)g_0000000141E0EFD0,this);}n8=0;nC=0;n18=0;n10=0;n14=0;pVtbl=g_00000001417B5AE0;p38=0;p40=0;p48=0;p50=0;n58=0;nb0=0;}
