#include <intrin.h>
struct String_140035890;struct View_140111C30{const char*text;unsigned long long size;};
String_140035890* sub_0000000140111C30(String_140035890*,const View_140111C30*); // 0x0000000140111C30
struct Shared_140144890{char gap[0x4688];volatile long count;};
void sub_0000000140144890(Shared_140144890**); // 0x0000000140144890
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct StackString{char*data;unsigned long long size;long long capacity;char storage[155];};
bool sub_00000001408E4E90(StackString*); // 0x00000001408E4E90
struct Capture{StackString text;Shared_140144890*shared;};struct Input{void*head;Capture capture;};
// Non-original StackString view: actual111C30 sets inlinecapacity154, 155bytes including NUL rounds fullobjecttoB8; nativepointerfollowsatB8.
// 0x00000001408F5D40
bool sub_00000001408F5D40(Input*self){auto source=&self->capture;Capture copy;sub_0000000140111C30(reinterpret_cast<String_140035890*>(&copy.text),reinterpret_cast<const View_140111C30*>(&source->text));copy.shared=source->shared;if(copy.shared)_InterlockedIncrement(&copy.shared->count);bool result=sub_00000001408E4E90(&copy.text);sub_0000000140144890(&copy.shared);if(copy.text.capacity>=0){auto data=copy.text.data;sub_0000000140BB4BD0()->Free(data);}return result;}

