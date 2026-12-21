using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original allocator-slot physical ABI model, canonical accessor retained.
static inline void*Allocate(U64 bytes){auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());auto fn=a->table->allocate;return fn(a,bytes,16);}static inline void Free(void*data){auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());a->table->free(a,data);}
#include <new>
#include <string.h>
struct String_140035890;struct String_14005CEC0;
void sub_000000014005CDA0(String_140035890*,const char*,U64); // 0x000000014005CDA0
void sub_000000014005CEC0(String_14005CEC0*,U64); // 0x000000014005CEC0
// iblis: differs Uses the header-only String_14005CEC0 parameter from verified05CEC0 definition, shared by this actual 1024-byte inline specialization; common String_140035890 declarations are smaller inline prefix views of the same growth ABI.
struct Text1024_4E3DE0{char*data;U64 size,capacity;char buffer[1024];Text1024_4E3DE0(const char*text){size=0;data=buffer;capacity=0x800000000000000full;data[0]=0;U64 n;if(*text){n=strlen(text);capacity=0x80000000000003ffull;sub_000000014005CEC0(reinterpret_cast<String_14005CEC0*>(this),n);if(n)memcpy(data,text,n);}else{n=0;capacity=0x80000000000003ffull;sub_000000014005CEC0(reinterpret_cast<String_14005CEC0*>(this),0);}data[n]=0;size=n;}~Text1024_4E3DE0(){if(!(capacity&0x8000000000000000ull)){auto old=data;Free(old);}}};
struct String_140035890{char*pData;U64 nSize,nCapacity;char aBuffer[16];String_140035890(Text1024_4E3DE0&&source){if(!(source.capacity&0x8000000000000000ull)){pData=source.data;nSize=source.size;nCapacity=source.capacity&0x7fffffffffffffffull;source.size=0;source.data=source.buffer;source.capacity=0x800000000000000full;source.buffer[0]=0;}else sub_000000014005CDA0(this,source.data,source.size);}};
struct JsonValue_4E3DE0{unsigned char bytes[16];};
static inline const char*Text_4E3DE0(const JsonValue_4E3DE0*value){unsigned short flags;memcpy(&flags,value->bytes+14,2);if(flags&0x1000)return reinterpret_cast<const char*>(value);U64 pointer;memcpy(&pointer,value->bytes+8,8);return reinterpret_cast<const char*>(pointer&0xffffffffffffull);}
// non-original observed JSON string-tag/48-bit-pointer view and inline64-to-inline16 String conversion, canonical initializer/growth prefixes retained.
// 0x00000001404E3DE0
String_140035890*sub_00000001404E3DE0(void*,String_140035890*out,const JsonValue_4E3DE0*value){Text1024_4E3DE0 text(Text_4E3DE0(value));return new(out)String_140035890(static_cast<Text1024_4E3DE0&&>(text));}
