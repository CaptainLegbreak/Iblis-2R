struct sub_0000000140B4D810_Object;
struct _RTL_SRWLOCK{void* Ptr;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
void sub_0000000140B4DDE0(void*,char*); // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141D26040; // 0x0000000141D26040
extern sub_0000000140B4D810_Object g_0000000141D260E0; // 0x0000000141D260E0
extern _RTL_SRWLOCK g_0000000141D260D8; // 0x0000000141D260D8
extern unsigned long long g_0000000141D26178;   // 0x0000000141D26178
struct Node28FCA0 {void* p0;Node28FCA0* next;};
struct Skills28FCA0 {Node28FCA0* first;};
struct Unit28FCA0 {char p0[0x100];Skills28FCA0* skills;};
// 0x0000000140248C90
void sub_0000000140248C90(Unit28FCA0* unit){if(unit){auto skills=unit->skills;if(skills){for(auto p=skills->first;p;){auto next=p->next;AcquireSRWLockExclusive(&g_0000000141D260D8);sub_0000000140B4DDE0(&g_0000000141D26040,(char*)p);ReleaseSRWLockExclusive(&g_0000000141D260D8);p=next;}AcquireSRWLockExclusive((_RTL_SRWLOCK*)&g_0000000141D26178);sub_0000000140B4DDE0(&g_0000000141D260E0,(char*)skills);ReleaseSRWLockExclusive((_RTL_SRWLOCK*)&g_0000000141D26178);unit->skills=0;}}}

