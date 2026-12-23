#include <new>
struct Allocator_140682150{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141722E28[]; // 0x0000000141722E28
void* Object_14066E350(void*,void*,void*); // 0x000000014066E350
struct Base_140682150{const void* pVtbl;char unk8[0x160];Base_140682150(void* a,void* b){Object_14066E350(this,a,b);}};
struct Object233350:Base_140682150{int type;float a,b,c,d,e,f,g;bool x,y;Object233350(void* first,void* second):Base_140682150(first,second){pVtbl=g_0000000141722E28;type=0;a=1;b=0;c=1;d=1;e=0;f=0;g=1;x=false;y=false;}};
// Non-original inferred float-property constructor model with actual base initialization boundary.
// 0x0000000140233350
Object233350* sub_0000000140233350(void* unused,void* a,void* b){auto memory=((Allocator_140682150*)((char*)&g_0000000141A87F18))->Allocate(400,4);return memory?new(memory)Object233350(a,b):nullptr;}
