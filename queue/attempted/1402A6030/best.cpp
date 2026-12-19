struct D2TileLibraryHashStrc;
#include <intrin.h>
struct Control2A6030 { void* vptr; volatile long uses; long weak; };
struct String_140035890 { char* pData; unsigned long long nSize,nCapacity; char aBuffer[16]; };
struct View_140111C30 { const char* pText; unsigned long long nLength; };
struct Object_1402A3120 { D2TileLibraryHashStrc** receiver; char buffer[0xB8]; void* object; Control2A6030* control; };
struct Owner2A6030 { void* vptr; D2TileLibraryHashStrc** receiver; View_140111C30 text; char gap[0xA8]; void* object; Control2A6030* control; };
String_140035890* sub_0000000140111C30(String_140035890*,const View_140111C30*); // 0x0000000140111C30
void sub_00000001402A3120(Object_1402A3120*); // 0x00000001402A3120
void sub_0000000140CA1920(D2TileLibraryHashStrc**,const char*); // 0x0000000140CA1920
// Non-original physical capture view: buffer includes local inline capacity. Failed acquire clears object only, retaining the observed copied control field.
// 0x00000001402A6030
bool sub_00000001402A6030(Owner2A6030* owner){
 Object_1402A3120 local;
 local.receiver=owner->receiver;
 sub_0000000140111C30((String_140035890*)local.buffer,&owner->text);
 auto control=owner->control;
 local.object=owner->object;
 local.control=control;
 if(control){
  long old=control->uses;
  while(old){
   long previous=_InterlockedCompareExchange(&control->uses,old+1,old);
   if(previous==old)goto acquired;
   old=previous;
  }
  local.object=nullptr;
 }
 acquired:
 sub_0000000140CA1920(local.receiver,((String_140035890*)local.buffer)->pData);
 sub_00000001402A3120(&local);
 return true;
}

