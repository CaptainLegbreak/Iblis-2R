void sub_00000001401C21E0(void*,void*,void*,void*,int,int,void*,int,void*); // 0x00000001401C21E0
void sub_00000001401C2990(void*,void*,void*,void*,void*,void*); // 0x00000001401C2990
struct ForwardPointer_1401C43F0{void* value;};
// non-original: single-pointer value view preserves all pointer bits and nullable forwarding; original parameter spelling unknown. Observed wrapper forwarding; volatile-qualified re-read of ordinary fifth parameter models its native post-call reload.
// 0x00000001401C43F0
void sub_00000001401C43F0(void*,ForwardPointer_1401C43F0 a,void* b,void* c,void* d,int e,int f,void* g,int h,void* i){sub_00000001401C21E0(a.value,b,c,d,e,f,g,h,i);auto next=*static_cast<void* volatile*>(&d);sub_00000001401C2990(a.value,b,c,next,next,g);}


