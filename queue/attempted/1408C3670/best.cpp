// non-original: selected owner publication stores retain observed independent state ordering.
struct Child{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void S4();virtual void S5();virtual void S6();virtual void Reset(void*);};
struct Entry{virtual void Destroy(int);char body[0x60];};
struct Owner{char prefix[0x30];int state;Entry*data;unsigned count;char gap44[0xC];int auxiliary;char gap54[0xC];Child**children;unsigned childCount;};
// Inferred actual104-byte polymorphic element range destruction and child reset sequence.
// 0x00000001408C3670
void sub_00000001408C3670(Owner*self,void*context){*reinterpret_cast<volatile int*>(&self->state)=0;auto first=self->children;auto last=first+self->childCount;for(;first!=last;++first)(*first)->Reset(context);unsigned old=self->count;long long delta=-static_cast<int>(old);if(delta<0){auto p=self->data+(old+delta);unsigned long long remaining=-delta;do{p->Destroy(0);++p;}while(--remaining);}*reinterpret_cast<volatile unsigned*>(&self->count)=0;self->auxiliary=0;}

