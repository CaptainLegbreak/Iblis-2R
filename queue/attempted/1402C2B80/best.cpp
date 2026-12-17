#include <cstddef>
// First-party string construction from a named JSON member; observed packed JSON member/value views, not a runtime/library reimplementation.
struct JsonMember{char name[16];union{char inlineText[16];struct{char pad[8];unsigned long long pointer;};};};struct JsonObject{unsigned count;unsigned pad;unsigned long long pointer;};
struct JsonObject;struct String_140035890{char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];String_140035890()=default;String_140035890(JsonObject*,const void*);};struct Inner_1405A26B0;
JsonMember** sub_0000000140069470(JsonObject*,JsonMember**,const void*); // 0x0000000140069470
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
void sub_0000000140088E90(Inner_1405A26B0*,Inner_1405A26B0*); // 0x0000000140088E90
void sub_0000000140069E00(void*,const char*,unsigned long long); // 0x0000000140069E00
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
inline bool HasBit(unsigned short bits,int index){unsigned short shifted=bits>>index;return (unsigned char)shifted&1;}
// 0x00000001402C2B80
String_140035890::String_140035890(JsonObject* object,const void* name){this->pData=this->aBuffer;this->nSize=0;this->nCapacity=0x800000000000000full;this->aBuffer[0]=0;JsonMember* found;auto result=sub_0000000140069470(object,&found,name);auto end=(JsonMember*)(object->pointer&0xffffffffffffull)+object->count;auto member=*result;if(member!=end&&HasBit(*(unsigned short*)((char*)member+0x1e),10)){unsigned short flags=*(unsigned short*)((char*)member+0x1e);const char* text;if(flags&0x1000)text=member->inlineText;else text=(const char*)(member->pointer&0xffffffffffffull);unsigned long long length=0;if(*text){length=~0ull;do{++length;}while(text[length]);}String_140035890 temporary;sub_000000014005CDA0(&temporary,text,length);sub_0000000140088E90((Inner_1405A26B0*)this,(Inner_1405A26B0*)&temporary);if(!(temporary.nCapacity&0x8000000000000000ull)){auto old=temporary.pData;sub_0000000140BB4BD0()->Free(old);}}else sub_0000000140069E00(this,nullptr,0);}
