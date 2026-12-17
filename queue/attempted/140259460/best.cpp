#include <new>
// Non-original explicit unrolling of the actual eight stat pairs preserves the first load temporary.
#include <cstring>
// Non-original cached eight-stat-pair node follows80-byte pool stride, ID/head and record array offsets.
struct Record1402A06A0;struct Node{int id,a[8],b[8],unused;Node* next;Node(int,const Record1402A06A0&);};struct Owner{char p[0x118];Node* first;};struct Record1402A06A0{char p[0x48];int a[8],b[8];char tail[0x14];};
Record1402A06A0* sub_00000001402A06A0(unsigned char,int); // 0x00000001402A06A0
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E14E60; // 0x0000000141E14E60
struct _RTL_SRWLOCK{void* Ptr;};
extern _RTL_SRWLOCK g_0000000141E14EF8; // 0x0000000141E14EF8
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*); // 0x0000000140BC8000
// Non-original constructor boundary models the actual zero-plus-eight-pair initialization.
inline Node::Node(int key,const Record1402A06A0& record){memset(this,0,sizeof(*this));id=key;for(int i=0;i<8;++i){a[i]=record.a[i];b[i]=record.b[i];}}
// 0x0000000140259460
Node* sub_0000000140259460(unsigned char version,Owner* owner,int id){for(auto p=owner->first;p;p=p->next)if(p->id==id)return p;auto record=sub_00000001402A06A0(version,id);AcquireSRWLockExclusive(&g_0000000141E14EF8);auto node=(Node*)sub_0000000140BC8000(&g_0000000141E14E60);ReleaseSRWLockExclusive(&g_0000000141E14EF8);new(node)Node(id,*record);node->next=owner->first;owner->first=node;return node;}


