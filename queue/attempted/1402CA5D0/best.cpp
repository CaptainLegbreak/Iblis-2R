#include <cstring>
#include <emmintrin.h>
// Non-original partial pooled record and owner link prefix.
struct Owner;
struct Node{int a,b,c,pad;Node* next;void* unused;int d,e;char tail[8]; void Initialize(Owner*,int,int,int,int,int);};struct Owner{char pad[0x98];Node* head;};
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E15610; // 0x0000000141E15610
struct _RTL_SRWLOCK{void* Ptr;};extern _RTL_SRWLOCK g_0000000141E156A8; // 0x0000000141E156A8
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*); // 0x0000000140BC8000
// Non-original object initialization boundary implements the same complete value initialization and owner-link publication.
inline void Node::Initialize(Owner* owner,int d,int b,int a,int c,int e){// Non-original unaligned vector value-initialization preserves the full48-byte zero snapshot.
auto zero=_mm_setzero_ps();_mm_storeu_ps((float*)this,zero);_mm_storeu_ps((float*)((char*)this+16),zero);_mm_storeu_ps((float*)((char*)this+32),zero);this->a=a;this->c=c;this->e=e;this->d=d;this->b=b;if(owner){this->next=owner->head;owner->head=this;}else this->next=nullptr;}
// 0x00000001402CA5D0
Node* sub_00000001402CA5D0(void*,Owner* owner,int d,int b,int a,int c,int e){AcquireSRWLockExclusive(&g_0000000141E156A8);auto node=(Node*)sub_0000000140BC8000(&g_0000000141E15610);ReleaseSRWLockExclusive(&g_0000000141E156A8);node->Initialize(owner,d,b,a,c,e);return node;}

