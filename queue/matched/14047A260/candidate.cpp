#include <new>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct String_14007A040{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
char* data;unsigned long long size,capacity;char inlineBuffer[16];struct DeferredInit{};String_14007A040(DeferredInit){};String_14007A040(){size=0;data=inlineBuffer;capacity=0x800000000000000Full;data[0]=0;}};
String_14007A040* sub_0000000140B4B100(String_14007A040*,unsigned long long); // 0x0000000140B4B100
struct Owner_140CB4170;
struct Item_140CB4170{char unknown[8];unsigned long long value;};
Item_140CB4170* sub_000000014047D030(Owner_140CB4170*); // 0x000000014047D030
// non-original: deferred-init tag creates a typed string whose contents are initialized by the real formatter before use; it preserves the observed typed capacity test without constructing an extra empty value.
// Inferred string conversion of current item value. Native calls getter with RCX=800000000000000F left by string construction, proving no valid owner argument here. The parameterless Win64 call-site view preserves this omitted input; full getter source is unknown.
// 0x000000014047A260
String_14007A040* sub_000000014047A260(String_14007A040* result){new(result)String_14007A040();auto item=((Item_140CB4170*(*)())sub_000000014047D030)();if(item){String_14007A040 temporary(String_14007A040::DeferredInit{});auto converted=sub_0000000140B4B100(&temporary,item->value);result->MoveFrom(*(String_14007A040*)converted);if((temporary.capacity&0x8000000000000000ull)==0){auto data=temporary.data;sub_0000000140B3AC60()->Free(data);}}return result;}

