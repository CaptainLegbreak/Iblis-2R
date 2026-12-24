#include "D2Assert.h"
struct Frame{unsigned short unknown;unsigned char index,delta,unused,flags;};
struct Animation{char pad[0x40];Frame*frames;char pad48[4];int position;char pad50[8];int index,delta,previousDelta;char pad64[6];unsigned char flags;};
// 0x00000001402386A0
int sub_00000001402386A0(Animation*self,int previous){int old=self->index;int index,delta,flags;if(self->frames){int fixed=self->position;int frame=fixed>>8;auto current=&self->frames[frame];D2_ASSERT(current);index=current->index;delta=current->delta;if(fixed==previous)flags=current->flags;else{int start=(previous>>8)+1;auto p=self->frames+(static_cast<long long>(previous>>8)+1);flags=0;if(start<=frame){unsigned long long n=static_cast<unsigned>(frame-start+1);do{auto flag=p->flags;++p;if(flag)flags=flag;}while(--n);}}}else{index=delta=flags=0;}int oldDelta=self->delta;self->index=index;self->delta=delta<<8;self->previousDelta=oldDelta;self->flags=static_cast<unsigned char>(flags);return index!=old;}
