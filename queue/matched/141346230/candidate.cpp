#include <algorithm>
#include <string.h>
using U64=unsigned long long;
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Alloc(U64,U64);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Address_13463A0{unsigned type,pad4;const char*name;U64 length;char pad18[0x18];unsigned ipv4;unsigned short port;};
struct String_140035890;
String_140035890*sub_00000001413463A0(Address_13463A0*,String_140035890*); // 0x00000001413463A0
// iblis: differs The actual Address_13463A0 and String_140035890 types are copied from13463A0 verified definition; earlier void*/Text_1413773F0 declaration is an opaque physical prefix view of the same formatter ABI.
struct String_140035890{char*pData;U64 nSize,nCapacity;char aBuffer[16];String_140035890(Address_13463A0*address,String_140035890*&result){result=sub_00000001413463A0(address,this);}~String_140035890(){if(!(nCapacity&0x8000000000000000ull)){auto data=pData;auto a=sub_0000000140BB4BD0();a->Free(data);}}};
static inline const U64& Length_1346230(const String_140035890&s){return s.nSize;}static inline const U64& Length_1346230(const Address_13463A0&s){return s.length;}
static inline const char*Data_1346230(const String_140035890&s){return s.pData;}static inline const char*Data_1346230(const Address_13463A0&s){return s.name;}
static inline const U64& Min_1346230(const U64&a,const U64&b){return b>=a?a:b;}
template<class Text>static inline int Compare_1346230(const Text&a,const Text&b){U64 count=Min_1346230(Length_1346230(a),Length_1346230(b));U64 nb=Length_1346230(b);U64 na=Length_1346230(a);int result=0;if(count)result=memcmp(Data_1346230(a),Data_1346230(b),count);if(!result)result=static_cast<int>(static_cast<unsigned>(na)-static_cast<unsigned>(nb));return result;}
// Non-original typed formatter-construction wrapper captures its physical returned pointer while ensuring constructor failure cannot run an uninitialized destructor. Verified formatter initializes each result completely.
// 0x0000000141346230
bool sub_0000000141346230(Address_13463A0*self,Address_13463A0*other){if(self->type!=other->type||self->port!=other->port)return false;if(self->type==2){if(self->ipv4&&other->ipv4)return self->ipv4==other->ipv4;if(!self->length||!other->length){String_140035890*right;String_140035890 b(other,right);String_140035890*left;String_140035890 a(self,left);return Compare_1346230(*left,*right)==0;}}return Compare_1346230(*self,*other)==0;}
