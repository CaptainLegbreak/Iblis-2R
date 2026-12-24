#include <new>
struct Allocator_1406127A0{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_0000000141636BD8[]; // 0x0000000141636BD8
void* Object_1405FEA10(void*,void*,void*); // 0x00000001405FEA10
struct Base_1406127A0{const void* pVtbl;char unk8[0x160];Base_1406127A0(void* a,void* b){Object_1405FEA10(this,a,b);}};
struct Object233350:Base_1406127A0{int type;float a,b,c,d,e,f,g;bool x,y;Object233350(void* first,void* second):Base_1406127A0(first,second){pVtbl=g_0000000141636BD8;type=0;a=1;b=0;c=1;d=1;e=0;f=0;g=1;x=false;y=false;}};
// Non-original inferred float-property constructor model with actual base initialization boundary.
// 0x00000001401EEC30
Object233350* sub_00000001401EEC30(void* unused,void* a,void* b){auto memory=((Allocator_1406127A0*)((char*)&g_0000000141998D18))->Allocate(400,4);return memory?new(memory)Object233350(a,b):nullptr;}
