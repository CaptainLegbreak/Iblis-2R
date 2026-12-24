#include <algorithm>
#include <string.h>
using U64=unsigned long long;
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Alloc(U64,U64);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Address_13463A0{unsigned type,pad4;const char*name;U64 length;char pad18[0x18];unsigned ipv4;unsigned short port;};
struct String_1400357E0;
String_1400357E0*sub_00000001412BF6B0(Address_13463A0*,String_1400357E0*); // 0x00000001412BF6B0
// iblis: differs The actual Address_13463A0 and String_1400357E0 types are copied from13463A0 verified definition; earlier void*/Text_1412E87A0 declaration is an opaque physical prefix view of the same formatter ABI.
struct String_1400357E0{char*pData;U64 nSize,nCapacity;char aBuffer[16];String_1400357E0(Address_13463A0*address,String_1400357E0*&result){result=sub_00000001412BF6B0(address,this);}~String_1400357E0(){if(!(nCapacity&0x8000000000000000ull)){auto data=pData;auto a=sub_0000000140B3AC60();a->Free(data);}}};
static inline const U64& Length_1346230(const String_1400357E0&s){return s.nSize;}static inline const U64& Length_1346230(const Address_13463A0&s){return s.length;}
static inline const char*Data_1346230(const String_1400357E0&s){return s.pData;}static inline const char*Data_1346230(const Address_13463A0&s){return s.name;}
static inline const U64& Min_1346230(const U64&a,const U64&b){return b>=a?a:b;}
template<class Text>static inline int Compare_1346230(const Text&a,const Text&b){U64 count=Min_1346230(Length_1346230(a),Length_1346230(b));U64 nb=Length_1346230(b);U64 na=Length_1346230(a);int result=0;if(count)result=memcmp(Data_1346230(a),Data_1346230(b),count);if(!result)result=static_cast<int>(static_cast<unsigned>(na)-static_cast<unsigned>(nb));return result;}
// Non-original typed formatter-construction wrapper captures its physical returned pointer while ensuring constructor failure cannot run an uninitialized destructor. Verified formatter initializes each result completely.
// 0x00000001412BF540
bool sub_00000001412BF540(Address_13463A0*self,Address_13463A0*other){if(self->type!=other->type||self->port!=other->port)return false;if(self->type==2){if(self->ipv4&&other->ipv4)return self->ipv4==other->ipv4;if(!self->length||!other->length){String_1400357E0*right;String_1400357E0 b(other,right);String_1400357E0*left;String_1400357E0 a(self,left);return Compare_1346230(*left,*right)==0;}}return Compare_1346230(*self,*other)==0;}
