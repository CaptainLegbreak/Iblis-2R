struct ObjectBase_1406186D0;
struct Panel_140603A00;
Panel_140603A00* sub_0000000140603A00(Panel_140603A00* pThis, const char* szName, void* pOwner);   // 0x0000000140603A00
extern char g_0000000141653720[]; // 0x0000000141653720
struct ObjectBase_1406186D0 {
 void* pVTable; char unk8[0x550];
 ObjectBase_1406186D0(void* pA,void* pB) { ((void*)sub_0000000140603A00((Panel_140603A00*)this, (const char*)pA, pB)); pVTable=g_0000000141653720; }
};
struct String_1406186D0 {
 char* pText; unsigned long long nLength,nCapacity; char text[16];
 String_1406186D0() { nLength=0; pText=text; nCapacity=0x800000000000000FULL; pText[0]=0; }
};
struct Object_1406186D0 : ObjectBase_1406186D0 {
 String_1406186D0 tString;
 unsigned long long n580; bool b588; unsigned long long n590,n598,n5A0; bool b5A8; char unk5A9[7]; int n5B0; unsigned char b5B4,b5B5; unsigned long long n5B8,n5C0;
 Object_1406186D0(void*,void*);
};
// 0x00000001406186D0
Object_1406186D0::Object_1406186D0(void* pA,void* pB) : ObjectBase_1406186D0(pA,pB), n580(0),b588(false),n590(0),n598(0),n5A0(0),b5A8(true),n5B0(0),b5B4(1),b5B5(0),n5B8(0x7FFFFFFF),n5C0(0x7FFFFFFF)
{
}
