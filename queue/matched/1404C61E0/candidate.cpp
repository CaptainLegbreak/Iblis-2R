#include <new>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_140088E90{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
char* data;unsigned long long size,capacity;char inlineBuffer[16];struct DeferredInit{};String_140088E90(DeferredInit){};String_140088E90(){size=0;data=inlineBuffer;capacity=0x800000000000000Full;data[0]=0;}};
String_140088E90* sub_0000000140BC5440(String_140088E90*,unsigned long long); // 0x0000000140BC5440
struct Owner_140D37580;
struct Item_140D37580{char unknown[8];unsigned long long value;};
Item_140D37580* sub_00000001404C9460(Owner_140D37580*); // 0x00000001404C9460
// non-original: deferred-init tag creates a typed string whose contents are initialized by the real formatter before use; it preserves the observed typed capacity test without constructing an extra empty value.
// Inferred string conversion of current item value. Native calls getter with RCX=800000000000000F left by string construction, proving no valid owner argument here. The parameterless Win64 call-site view preserves this omitted input; full getter source is unknown.
// 0x00000001404C61E0
String_140088E90* sub_00000001404C61E0(String_140088E90* result){new(result)String_140088E90();auto item=((Item_140D37580*(*)())sub_00000001404C9460)();if(item){String_140088E90 temporary(String_140088E90::DeferredInit{});auto converted=sub_0000000140BC5440(&temporary,item->value);result->MoveFrom(*(String_140088E90*)converted);if((temporary.capacity&0x8000000000000000ull)==0){auto data=temporary.data;sub_0000000140BB4BD0()->Free(data);}}return result;}

