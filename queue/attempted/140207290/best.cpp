void sub_0000000140204FC0(void*,void*,void*,void*,int,int,void*,int,void*); // 0x0000000140204FC0
void sub_0000000140205770(void*,void*,void*,void*,void*,void*); // 0x0000000140205770
struct ForwardPointer_140207290{void* value;};
// non-original: single-pointer value view preserves all pointer bits and nullable forwarding; original parameter spelling unknown. Observed wrapper forwarding; volatile-qualified re-read of ordinary fifth parameter models its native post-call reload.
// 0x0000000140207290
void sub_0000000140207290(void*,ForwardPointer_140207290 a,void* b,void* c,void* d,int e,int f,void* g,int h,void* i){sub_0000000140204FC0(a.value,b,c,d,e,f,g,h,i);auto next=*static_cast<void* volatile*>(&d);sub_0000000140205770(a.value,b,c,next,next,g);}


