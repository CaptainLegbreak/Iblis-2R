struct Camera_14058B180;
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
Camera_14058B180* sub_0000000140801D40(); // 0x0000000140801D40
struct Queue_14084F230;
void sub_00000001408EB180(Queue_14084F230*,void*,Camera_14058B180*); // 0x00000001408EB180
struct Config_14092DA30;
extern Config_14092DA30* g_00000001418BE870;   // 0x00000001418BE870
struct Flag_14084F230{char pad[0x94];bool active;};struct Indirect_14084F230{Flag_14084F230*p;};struct Entry_14084F230{char pad[16];Indirect_14084F230**p;};struct Array_14084F230{Entry_14084F230*p;unsigned long long n;};struct Object_14084F230{void*pad;Array_14084F230*a;};struct Link_14084F230{Object_14084F230*p;};struct Context_14084F230{char pad[24];Link_14084F230*p;};
struct State_14084F230{char pad[0x128f4];float value;bool enabled;};struct Owner_14084F230{void*pad;State_14084F230*s;};
// 0x000000014084F230
void sub_000000014084F230(Owner_14084F230*o,void*arg){auto s=o->s;if(s->enabled&&s->value>0.0f){auto a=static_cast<Context_14084F230*>((void*)g_00000001418BE870)->p->p->a;auto end=a->p+a->n;for(auto p=a->p;p!=end;++p){if((*p->p)->p->active){sub_00000001407EA880();auto camera=sub_0000000140801D40();sub_00000001408EB180(reinterpret_cast<Queue_14084F230*>(reinterpret_cast<char*>(s)+0x12780),arg,camera);return;}}}}
