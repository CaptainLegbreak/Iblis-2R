// Source by chat 2r-mkh0 (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// non-original: volatile initialization views preserve separate observed scalar stores and vtable-store order.

struct CRITICAL_SECTION{void* DebugInfo;long LockCount,RecursionCount;void* OwningThread;void* LockSemaphore;unsigned long long SpinCount;};
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern CRITICAL_SECTION g_0000000141E2A238; // 0x0000000141E2A238
struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108; // 0x0000000141DEA108
extern long long g_0000000141E0EFC8; // 0x0000000141E0EFC8
extern long long g_0000000141E0EFA0; // 0x0000000141E0EFA0
struct ClassInfo;
ClassInfo* sub_0000000140F95570(char* pObject);   // 0x0000000140F95570
void sub_00000001407EEF60(void*,void*,void*,void*); // 0x00000001407EEF60
void sub_0000000140F86600(char* pObject);   // 0x0000000140F86600
extern const char g_00000001417B5C50[]; // 0x00000001417B5C50
struct Object_140F958F0{const void*volatile pVtbl;volatile int n8,nC,n10;volatile short n14;char unknown16[2];volatile int n18;char unknown1C[0x38-0x1C];void* p38;void* p40;void* p48;void* p50;void*p58;Object_140F958F0();};
// 0x0000000140F958F0
Object_140F958F0::Object_140F958F0(){EnterCriticalSection(&g_0000000141E2A238);bool active=g_0000000141DEA108!=nullptr;LeaveCriticalSection(&g_0000000141E2A238);if(active){void* callback=(void*)g_0000000141E0EFC8;if(!callback)callback=((void*)sub_0000000140F95570((char*)this));sub_00000001407EEF60(nullptr,callback,(void*)g_0000000141E0EFA0,this);}sub_0000000140F86600((char*)this);n8=0;nC=0;n18=0;pVtbl=g_00000001417B5C50;n10=0;n14=0;p38=nullptr;p40=nullptr;p48=nullptr;p58=nullptr;}
