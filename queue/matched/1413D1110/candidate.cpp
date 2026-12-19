#include <cstring>
struct ProtoString_1413B9650{char*pData;unsigned long long nSize;};
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
struct Child{void*vptr;char*unknownData;unsigned long long unknownSize;char gap18[0x18];unsigned flags;char gap34[4];ProtoString_1413B9650*name;unsigned long long number;};
struct Message{void*vptr;char*unknownData;unsigned long long unknownSize;char gap18[0x18];unsigned flags;char gap34[4];ProtoString_1413B9650*first,*second;Child*child;bool enabled;};
inline void ClearText(ProtoString_1413B9650*p,ProtoString_1413B9650*empty){if(p!=empty){p->pData[0]=0;p->nSize=0;}}
inline void ClearChild(Child*self,ProtoString_1413B9650*empty){if(self->flags&3){if(self->flags&1)ClearText(self->name,empty);self->number=0;}memset(&self->flags,0,sizeof(self->flags));self->unknownData[0]=0;self->unknownSize=0;}
// Inferred generated clear with actual shared empty-string snapshot and nested child clear; member flags remain live reads after potentially aliasing string writes.
// 0x00000001413D1110
void sub_00000001413D1110(Message*self){if(self->flags&15){auto empty=g_0000000141DEAF58;if(self->flags&1)ClearText(self->first,empty);if(static_cast<unsigned char>(self->flags>>1)&1)ClearText(self->second,empty);self->enabled=false;if(static_cast<unsigned char>(self->flags>>3)&1){auto child=self->child;if(child)ClearChild(child,empty);}}memset(&self->flags,0,sizeof(self->flags));self->unknownData[0]=0;self->unknownSize=0;}

