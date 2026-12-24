struct D2TileLibraryHashStrc;
#include <intrin.h>
struct Control2A6030 { void* vptr; volatile long uses; long weak; };
struct String_1400357E0 { char* pData; unsigned long long nSize,nCapacity; char aBuffer[16]; };
struct View_1400F2880 { const char* pText; unsigned long long nLength; };
struct Object_14025B3D0 { D2TileLibraryHashStrc** receiver; char buffer[0xB8]; void* object; Control2A6030* control; };
struct Owner2A6030 { void* vptr; D2TileLibraryHashStrc** receiver; View_1400F2880 text; char gap[0xA8]; void* object; Control2A6030* control; };
String_1400357E0* sub_00000001400F2880(String_1400357E0*,const View_1400F2880*); // 0x00000001400F2880
void sub_000000014025B3D0(Object_14025B3D0*); // 0x000000014025B3D0
void sub_0000000140C25E10(D2TileLibraryHashStrc**,const char*); // 0x0000000140C25E10
// Non-original physical capture view: buffer includes local inline capacity. Failed acquire clears object only, retaining the observed copied control field.
// 0x000000014025E2E0
bool sub_000000014025E2E0(Owner2A6030* owner){
 Object_14025B3D0 local;
 local.receiver=owner->receiver;
 sub_00000001400F2880((String_1400357E0*)local.buffer,&owner->text);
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
 sub_0000000140C25E10(local.receiver,((String_1400357E0*)local.buffer)->pData);
 sub_000000014025B3D0(&local);
 return true;
}

