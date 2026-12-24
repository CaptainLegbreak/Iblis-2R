struct Owner_140186870;
void sub_0000000140186700(Owner_140186870*); // 0x0000000140186700
void sub_0000000140612B60(void*); // 0x0000000140612B60
void sub_0000000140063C80(void*,unsigned long long); // 0x0000000140063C80
// iblis: differs the deleting-destructor branch passes memory and size, even though the verified no-op stub ignores them.
extern const char g_00000001416538A0[]; // 0x00000001416538A0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct IAllocator_415AEB00 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
struct Component_14061B640 { const void* pVTable; };
struct Object_14061B640 {
 char opaque0[0x12E8]; bool bActive; char opaque12E9[0x1300-0x12E9];
 Component_14061B640 first;
 char opaque1308[0x1D90-0x1308]; Component_14061B640 second;
};
// non-original: explicit body represents the compiler-generated deleting-destructor flags wrapper.
// 0x000000014061B640
Object_14061B640* sub_000000014061B640(Object_14061B640* pObject,unsigned int nFlags)
{
 pObject->second.pVTable=g_00000001416538A0;
 sub_0000000140186700((Owner_140186870*)&pObject->second);
 pObject->first.pVTable=g_00000001416538A0;
 sub_0000000140186700((Owner_140186870*)&pObject->first);
 pObject->bActive=false;
 sub_0000000140612B60(pObject);
 if(nFlags&1){
  if(!(nFlags&4))((IAllocator_415AEB00*)((char*)&g_0000000141998D18))->Free(pObject);
  else sub_0000000140063C80(pObject,0x2820);
 }
 return pObject;
}

