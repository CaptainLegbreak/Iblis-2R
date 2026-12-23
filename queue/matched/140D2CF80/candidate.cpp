#include <new>
struct InlineString16
{
 char* pData;unsigned long long nSize,nCapacity;char aInline[16];
 InlineString16::InlineString16(); // 0x000000014005EF60
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern char g_000000014179D4D0[]; // 0x000000014179D4D0
void* Object_14066E350(void*,void*,void*); // 0x000000014066E350
struct Allocator{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned);};
struct Base{char base[0x168];Base(void* a,void* b){Object_14066E350(this,a,b);*reinterpret_cast<void**>(this)=g_000000014179D4D0;}};struct Object:Base{void* owned=nullptr;char unknown170[0x28];bool active=false;char gap199[7];InlineString16 strings[3];Object(void* a,void* b):Base(a,b){}};
// Inferred allocation factory; exact object extent536 comes from actual allocation argument.
// 0x0000000140D2CF80
Object* sub_0000000140D2CF80(void*,void* first,void* second){auto self=static_cast<Object*>(reinterpret_cast<Allocator*>((char*)&g_0000000141A87F18)->Allocate(0x218,4));if(self){new(self) Object(first,second);return self;}return nullptr;}

