struct Camera_1405F9FB0;
struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
Camera_1405F9FB0* sub_0000000140872F80(); // 0x0000000140872F80
struct Queue_1408C0730;
void sub_000000014095DE50(Queue_1408C0730*,void*,Camera_1405F9FB0*); // 0x000000014095DE50
struct Config_1409A0670;
extern Config_1409A0670* g_00000001419ADDE0;   // 0x00000001419ADDE0
struct Flag_1408C0730{char pad[0x94];bool active;};struct Indirect_1408C0730{Flag_1408C0730*p;};struct Entry_1408C0730{char pad[16];Indirect_1408C0730**p;};struct Array_1408C0730{Entry_1408C0730*p;unsigned long long n;};struct Object_1408C0730{void*pad;Array_1408C0730*a;};struct Link_1408C0730{Object_1408C0730*p;};struct Context_1408C0730{char pad[24];Link_1408C0730*p;};
struct State_1408C0730{char pad[0x128f4];float value;bool enabled;};struct Owner_1408C0730{void*pad;State_1408C0730*s;};
// 0x00000001408C0730
void sub_00000001408C0730(Owner_1408C0730*o,void*arg){auto s=o->s;if(s->enabled&&s->value>0.0f){auto a=static_cast<Context_1408C0730*>((void*)g_00000001419ADDE0)->p->p->a;auto end=a->p+a->n;for(auto p=a->p;p!=end;++p){if((*p->p)->p->active){sub_000000014085BA30();auto camera=sub_0000000140872F80();sub_000000014095DE50(reinterpret_cast<Queue_1408C0730*>(reinterpret_cast<char*>(s)+0x12780),arg,camera);return;}}}}
