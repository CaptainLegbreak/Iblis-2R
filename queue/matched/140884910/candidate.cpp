#include <intrin.h>
struct String_1400357E0;struct View_1400F2880{const char*text;unsigned long long size;};
String_1400357E0* sub_00000001400F2880(String_1400357E0*,const View_1400F2880*); // 0x00000001400F2880
struct Shared_14011F490{char gap[0x4688];volatile long count;};
void sub_000000014011F490(Shared_14011F490**); // 0x000000014011F490
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct StackString{char*data;unsigned long long size;long long capacity;char storage[155];};
bool sub_0000000140873A60(StackString*); // 0x0000000140873A60
struct Capture{StackString text;Shared_14011F490*shared;};struct Input{void*head;Capture capture;};
// Non-original StackString view: actual111C30 sets inlinecapacity154, 155bytes including NUL rounds fullobjecttoB8; nativepointerfollowsatB8.
// 0x0000000140884910
bool sub_0000000140884910(Input*self){auto source=&self->capture;Capture copy;sub_00000001400F2880(reinterpret_cast<String_1400357E0*>(&copy.text),reinterpret_cast<const View_1400F2880*>(&source->text));copy.shared=source->shared;if(copy.shared)_InterlockedIncrement(&copy.shared->count);bool result=sub_0000000140873A60(&copy.text);sub_000000014011F490(&copy.shared);if(copy.text.capacity>=0){auto data=copy.text.data;sub_0000000140B3AC60()->Free(data);}return result;}

