struct Allocator_140CCB270 {virtual void v0();virtual void* Allocate(unsigned __int64,unsigned __int64);};
extern char g_0000000141A87F18[]; // 0x0000000141A87F18
extern const char g_0000000141796D10[]; // 0x0000000141796D10
void* sub_0000000140190540(void*,void*,void*); // 0x0000000140190540
// non-original: inferred derived-prefix constructor, scalar pointer-member writes preserved explicitly.
struct Object_140CCB270{const void* vtable;char prefix[0x198];void* volatile p0;void* volatile p1;void* volatile p2;void* volatile p3;void* volatile p4;void* volatile p5;};
// 0x0000000140CCB270
Object_140CCB270* sub_0000000140CCB270(void*,void* first,void* second){
 auto self=(Object_140CCB270*)((Allocator_140CCB270*)g_0000000141A87F18)->Allocate(sizeof(Object_140CCB270),4);
 if(self){sub_0000000140190540(self,first,second);self->p0=nullptr;self->p1=nullptr;self->p2=nullptr;self->p3=nullptr;self->p4=nullptr;self->p5=nullptr;self->vtable=g_0000000141796D10;}
 return self;
}
