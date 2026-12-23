#include <new>
struct Owner;
struct Node { int a, b, c, pad; Node* next; void* unused; int d, e; char tail[8]; };
struct Owner { char pad[0x98]; Node* head; };
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E15610;   // 0x0000000141E15610
struct _RTL_SRWLOCK { void* Ptr; };
extern _RTL_SRWLOCK g_0000000141E156A8;   // 0x0000000141E156A8
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*);   // 0x0000000140BC8000
struct Guard { void* p; Guard(void* q) : p(q) { AcquireSRWLockExclusive(p); } ~Guard() { ReleaseSRWLockExclusive(p); } };
inline void* Alloc() { Guard g(&g_0000000141E156A8); return sub_0000000140BC8000(&g_0000000141E15610); }
// 0x00000001402CA5D0
Node* sub_00000001402CA5D0(void*, Owner* owner, int d, int b, int a, int c, int e)
{
    Node* n = (Node*)Alloc(); *n = Node(); n->d = d; n->b = b; n->a = a; n->c = c; n->e = e; if (owner) { n->next = owner->head; owner->head = n; } else n->next = 0; return n;
}
