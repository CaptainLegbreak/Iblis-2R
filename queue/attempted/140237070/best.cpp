struct JsonFlagBits{unsigned short unused:10;unsigned short string:1;unsigned short rest:5;};
#include <cstring>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_140035890{char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
void sub_0000000140088E90(void*,String_140035890*); // 0x0000000140088E90
void sub_0000000140069E00(void*,const char*,unsigned long long); // 0x0000000140069E00
struct JsonValue{unsigned long long data,flags;};struct JsonMember{JsonValue name,value;};struct JsonObject{unsigned count,capacity;unsigned long long members;};
JsonMember** sub_0000000140069470(JsonObject*,JsonMember**,const void*); // 0x0000000140069470
struct Context237070{JsonObject* object;};
// Non-original live JSON representation and string views match verified low48-bit member/string convention.
// 0x0000000140237070
bool sub_0000000140237070(Context237070* context,const void* key,void* output){JsonMember* at;sub_0000000140069470(context->object,&at,key);auto object=context->object;auto end=(JsonMember*)(object->members&0xFFFFFFFFFFFFULL)+object->count;if(at!=end && ((JsonFlagBits*)((char*)&at->value+14))->string){auto value=&at->value;const char* text;if((*(unsigned short*)((char*)value+14)&0x1000))text=(const char*)value;else text=(const char*)(value->flags&0xFFFFFFFFFFFFULL);unsigned long long length=*text?strlen(text):0;String_140035890 string;sub_000000014005CDA0(&string,text,length);sub_0000000140088E90(output,&string);if(!(string.nCapacity&0x8000000000000000ULL)){auto data=string.pData;sub_0000000140BB4BD0()->Free(data);}return true;}sub_0000000140069E00(output,0,0);return false;}

