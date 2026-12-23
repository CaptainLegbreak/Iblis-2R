struct sub_0000000140BC7BB0_Object;
struct _RTL_SRWLOCK{void* Ptr;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
void sub_0000000140BC8180(void*,char*); // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E152C0; // 0x0000000141E152C0
extern sub_0000000140BC7BB0_Object g_0000000141E15360; // 0x0000000141E15360
extern _RTL_SRWLOCK g_0000000141E15358; // 0x0000000141E15358
extern unsigned long long g_0000000141E153F8;   // 0x0000000141E153F8
struct Node28FCA0 {void* p0;Node28FCA0* next;};
struct Skills28FCA0 {Node28FCA0* first;};
struct Unit28FCA0 {char p0[0x100];Skills28FCA0* skills;};
// 0x000000014028FCA0
void sub_000000014028FCA0(Unit28FCA0* unit){if(unit){auto skills=unit->skills;if(skills){for(auto p=skills->first;p;){auto next=p->next;AcquireSRWLockExclusive(&g_0000000141E15358);sub_0000000140BC8180(&g_0000000141E152C0,(char*)p);ReleaseSRWLockExclusive(&g_0000000141E15358);p=next;}AcquireSRWLockExclusive((_RTL_SRWLOCK*)&g_0000000141E153F8);sub_0000000140BC8180(&g_0000000141E15360,(char*)skills);ReleaseSRWLockExclusive((_RTL_SRWLOCK*)&g_0000000141E153F8);unit->skills=0;}}}

