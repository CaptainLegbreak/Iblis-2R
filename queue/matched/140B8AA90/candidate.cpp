#include <new>
struct String_1400357E0{char* pData;unsigned long long nSize,nCapacity;char buffer[16];String_1400357E0(const String_1400357E0&);};
void sub_000000014005CDB0(String_1400357E0*,const char*,unsigned long long); // 0x000000014005CDB0
inline String_1400357E0::String_1400357E0(const String_1400357E0& other){sub_000000014005CDB0(this,other.pData,other.nSize);}
struct alignas(8) Value_140B8AA90{char data[0x100];Value_140B8AA90(const Value_140B8AA90&);};
struct Record_14063F090;
Record_14063F090* sub_000000014063F090(Record_14063F090* pThis, const Record_14063F090* pOther);   // 0x000000014063F090
inline Value_140B8AA90::Value_140B8AA90(const Value_140B8AA90& source){sub_000000014063F090((Record_14063F090*)this, (const Record_14063F090*)&source);}
template<class T>struct Optional_140B8AA90{union{T value;};bool engaged;Optional_140B8AA90(const Optional_140B8AA90& other):engaged(other.engaged){if(engaged)new(&value)T(other.value);}};
struct Object_140B8AA90{int first,second;String_1400357E0 text;Optional_140B8AA90<String_1400357E0> name;Optional_140B8AA90<unsigned long long> id;Optional_140B8AA90<Value_140B8AA90> value;Optional_140B8AA90<int> number;Object_140B8AA90(const Object_140B8AA90&);};
// Inferred optional-member copy constructor; unions retain inactive storage without reading it.
// 0x0000000140B8AA90
Object_140B8AA90::Object_140B8AA90(const Object_140B8AA90& other):first(other.first),second(other.second),text(other.text),name(other.name),id(other.id),value(other.value),number(other.number){}
