// non-original: volatile initialization views preserve separate observed scalar stores and vtable-store order.

struct CRITICAL_SECTION{void* DebugInfo;long LockCount,RecursionCount;void* OwningThread;void* LockSemaphore;unsigned long long SpinCount;};
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern CRITICAL_SECTION g_0000000141E2A238; // 0x0000000141E2A238
struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108; // 0x0000000141DEA108
extern long long g_0000000141E0EE08; // 0x0000000141E0EE08
extern long long g_0000000141E0EE20; // 0x0000000141E0EE20
struct ClassInfo;
ClassInfo* sub_0000000140F71F20(char* pObject);   // 0x0000000140F71F20
void sub_00000001407EEF60(void*,void*,void*,void*); // 0x00000001407EEF60
extern const char g_00000001417B17E8[]; // 0x00000001417B17E8
struct Object_140F72BD0{const void*volatile pVtbl;volatile int n8,nC,n10;volatile short n14;char unknown16[2];volatile int n18;char unknown1C[0x38-0x1C];void* p38;void* p40;void* p48;void* p50;void*p58;void* p60;void* p68;Object_140F72BD0();};
// 0x0000000140F72BD0
Object_140F72BD0::Object_140F72BD0(){EnterCriticalSection(&g_0000000141E2A238);bool active=g_0000000141DEA108!=nullptr;LeaveCriticalSection(&g_0000000141E2A238);if(active){void* callback=(void*)g_0000000141E0EE08;if(!callback)callback=((void*)sub_0000000140F71F20((char*)this));sub_00000001407EEF60(nullptr,callback,(void*)g_0000000141E0EE20,this);}n8=0;nC=0;n18=0;n10=0;n14=0;pVtbl=g_00000001417B17E8;p38=nullptr;p40=nullptr;p48=nullptr;p50=nullptr;p58=nullptr;p60=nullptr;}
