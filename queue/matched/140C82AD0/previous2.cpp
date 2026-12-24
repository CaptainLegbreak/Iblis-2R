#include "D2R/Allocator.h"
#include <new>
extern const char g_0000000141750B40[]; // 0x0000000141750B40
#pragma pack(push,4)
struct Payload_140C82AD0 {unsigned long long n14,n1C;unsigned int n24;unsigned short n28;unsigned char n2A;Payload_140C82AD0():n14(0),n1C(0),n24(0),n28(0),n2A(0){} };
struct Node_140C82AD0 {const void* pVtbl;unsigned long long n8;unsigned int n10;Payload_140C82AD0 t14;Node_140C82AD0():pVtbl(g_0000000141750B40),n8(0){n10=0;} };
#pragma pack(pop)
struct Object_140C82AD0 {char unk0[0x10];unsigned int nFlags;char unk14[0x88-0x14];Node_140C82AD0* p88;};
// 0x0000000140C82AD0
Node_140C82AD0* sub_0000000140C82AD0(Object_140C82AD0* pThis){pThis->nFlags|=0x1000;if(!pThis->p88){void* pMemory=GetAllocator()->Allocate(48,16);Node_140C82AD0* pNew=pMemory?new(pMemory)Node_140C82AD0:nullptr;pThis->p88=pNew;}return pThis->p88;}

