#include <intrin.h>
void* sub_0000000140666EE0(void*,void*,void*); // 0x0000000140666EE0
extern void* g_000000014171FB88[]; // 0x000000014171FB88
struct Vec2{float x,y;};struct Vec3{float x,y,z;};
#pragma pack(push,4)
struct Owner{void**vptr;char base[0x80];Vec3 position;Vec3 size;Vec3 scale;Vec3 a;Vec2 b;unsigned long long c0,c8,d0,d8,e0;unsigned short e8;unsigned short unknownEA;float extra[4];unsigned long long fc;};
#pragma pack(pop)
// Non-original field names; exact observed scalar/vector initialization and forwarded real base constructor args.
// 0x00000001401F2170
Owner* sub_00000001401F2170(Owner*self,void*a,void*b){sub_0000000140666EE0(self,a,b);self->vptr=g_000000014171FB88;self->position={0,0,0};self->size={1,0,1};self->scale={1,1,0};self->a={0,0,0};self->b={0,0};self->c0=0;self->c8=0;self->d0=0;self->d8=0;self->e0=0;self->e8=0;_mm_storeu_ps(self->extra,_mm_setzero_ps());self->fc=0;return self;}

