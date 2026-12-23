struct Owner_1401C8C90;
void sub_00000001401C8B20(Owner_1401C8C90*); // 0x00000001401C8B20
void sub_0000000140682510(void*); // 0x0000000140682510
void sub_000000014005F410(void*,unsigned long long); // 0x000000014005F410
// iblis: differs the deleting-destructor branch passes memory and size, even though the verified no-op stub ignores them.
extern const char g_0000000141740528[]; // 0x0000000141740528
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct IAllocator_415AEB00 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
struct Component_14068B030 { const void* pVTable; };
struct Object_14068B030 {
 char opaque0[0x12E8]; bool bActive; char opaque12E9[0x1300-0x12E9];
 Component_14068B030 first;
 char opaque1308[0x1D90-0x1308]; Component_14068B030 second;
};
// non-original: explicit body represents the compiler-generated deleting-destructor flags wrapper.
// 0x000000014068B030
Object_14068B030* sub_000000014068B030(Object_14068B030* pObject,unsigned int nFlags)
{
 pObject->second.pVTable=g_0000000141740528;
 sub_00000001401C8B20((Owner_1401C8C90*)&pObject->second);
 pObject->first.pVTable=g_0000000141740528;
 sub_00000001401C8B20((Owner_1401C8C90*)&pObject->first);
 pObject->bActive=false;
 sub_0000000140682510(pObject);
 if(nFlags&1){
  if(!(nFlags&4))((IAllocator_415AEB00*)((char*)&g_0000000141A87F18))->Free(pObject);
  else sub_000000014005F410(pObject,0x2820);
 }
 return pObject;
}

