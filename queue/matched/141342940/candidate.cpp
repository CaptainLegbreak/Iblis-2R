#include <cstring>
struct ProtoString_14132B2C0{char*pData;unsigned long long nSize;};
extern ProtoString_14132B2C0* g_0000000141CFBD30; // 0x0000000141CFBD30
struct Child{void*vptr;char*unknownData;unsigned long long unknownSize;char gap18[0x18];unsigned flags;char gap34[4];ProtoString_14132B2C0*name;unsigned long long number;};
struct Message{void*vptr;char*unknownData;unsigned long long unknownSize;char gap18[0x18];unsigned flags;char gap34[4];ProtoString_14132B2C0*first,*second;Child*child;bool enabled;};
inline void ClearText(ProtoString_14132B2C0*p,ProtoString_14132B2C0*empty){if(p!=empty){p->pData[0]=0;p->nSize=0;}}
inline void ClearChild(Child*self,ProtoString_14132B2C0*empty){if(self->flags&3){if(self->flags&1)ClearText(self->name,empty);self->number=0;}memset(&self->flags,0,sizeof(self->flags));self->unknownData[0]=0;self->unknownSize=0;}
// Inferred generated clear with actual shared empty-string snapshot and nested child clear; member flags remain live reads after potentially aliasing string writes.
// 0x0000000141342940
void sub_0000000141342940(Message*self){if(self->flags&15){auto empty=g_0000000141CFBD30;if(self->flags&1)ClearText(self->first,empty);if(static_cast<unsigned char>(self->flags>>1)&1)ClearText(self->second,empty);self->enabled=false;if(static_cast<unsigned char>(self->flags>>3)&1){auto child=self->child;if(child)ClearChild(child,empty);}}memset(&self->flags,0,sizeof(self->flags));self->unknownData[0]=0;self->unknownSize=0;}

