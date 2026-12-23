struct ObjectBase_1406880C0;
struct Panel_1406732B0;
Panel_1406732B0* sub_00000001406732B0(Panel_1406732B0* pThis, const char* szName, void* pOwner);   // 0x00000001406732B0
extern char g_00000001417403A8[]; // 0x00000001417403A8
struct ObjectBase_1406880C0 {
 void* pVTable; char unk8[0x550];
 ObjectBase_1406880C0(void* pA,void* pB) { ((void*)sub_00000001406732B0((Panel_1406732B0*)this, (const char*)pA, pB)); pVTable=g_00000001417403A8; }
};
struct String_1406880C0 {
 char* pText; unsigned long long nLength,nCapacity; char text[16];
 String_1406880C0() { nLength=0; pText=text; nCapacity=0x800000000000000FULL; pText[0]=0; }
};
struct Object_1406880C0 : ObjectBase_1406880C0 {
 String_1406880C0 tString;
 unsigned long long n580; bool b588; unsigned long long n590,n598,n5A0; bool b5A8; char unk5A9[7]; int n5B0; unsigned char b5B4,b5B5; unsigned long long n5B8,n5C0;
 Object_1406880C0(void*,void*);
};
// 0x00000001406880C0
Object_1406880C0::Object_1406880C0(void* pA,void* pB) : ObjectBase_1406880C0(pA,pB), n580(0),b588(false),n590(0),n598(0),n5A0(0),b5A8(true),n5B0(0),b5B4(1),b5B5(0),n5B8(0x7FFFFFFF),n5C0(0x7FFFFFFF)
{
}
