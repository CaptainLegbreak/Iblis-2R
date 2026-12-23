#include <new>
#include <cstring>
struct Allocator_140682150{virtual void Slot0();virtual void* Allocate(unsigned __int64,unsigned __int64);};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141746DF0[]; // 0x0000000141746DF0
void* Object_14066E350(void*,void*,void*); // 0x000000014066E350
struct Base_140682150{const void* pVtbl;char unk8[0x160];Base_140682150(void* a,void* b){Object_14066E350(this,a,b);}};
struct Object_1406C9E20:Base_140682150{unsigned __int64 initial[2];void* p178;void* p180;void* p188;unsigned int n190;void* p198;Object_1406C9E20(void* a,void* b):Base_140682150(a,b){pVtbl=g_0000000141746DF0;memset(initial,0,sizeof initial);p178=nullptr;p180=nullptr;p188=nullptr;n190=0;p198=nullptr;}};
// Inferred derived widget allocation; verified682150 base constructor/layout reused, ordinary member zeroing.
// 0x00000001406C9E20
Object_1406C9E20* sub_00000001406C9E20(void*,void* first,void* second){void* memory=((Allocator_140682150*)((char*)&g_0000000141A87F18))->Allocate(sizeof(Object_1406C9E20),4);return memory?new(memory)Object_1406C9E20(first,second):nullptr;}
