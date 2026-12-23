#include <new>
struct String_140035890{char* pData;unsigned long long nSize,nCapacity;char buffer[16];String_140035890(const String_140035890&);};
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
inline String_140035890::String_140035890(const String_140035890& other){sub_000000014005CDA0(this,other.pData,other.nSize);}
struct alignas(8) Value_140C05880{char data[0x120];Value_140C05880(const Value_140C05880&);};
struct Record_1406AE850;
Record_1406AE850* sub_00000001406AE850(Record_1406AE850* pThis, const Record_1406AE850* pOther);   // 0x00000001406AE850
inline Value_140C05880::Value_140C05880(const Value_140C05880& source){sub_00000001406AE850((Record_1406AE850*)this, (const Record_1406AE850*)&source);}
template<class T>struct Optional_140C05880{union{T value;};bool engaged;Optional_140C05880(const Optional_140C05880& other):engaged(other.engaged){if(engaged)new(&value)T(other.value);}};
struct Object_140C05880{int first,second;String_140035890 text;Optional_140C05880<String_140035890> name;Optional_140C05880<unsigned long long> id;Optional_140C05880<Value_140C05880> value;Optional_140C05880<int> number;Object_140C05880(const Object_140C05880&);};
// Inferred optional-member copy constructor; unions retain inactive storage without reading it.
// 0x0000000140C05880
Object_140C05880::Object_140C05880(const Object_140C05880& other):first(other.first),second(other.second),text(other.text),name(other.name),id(other.id),value(other.value),number(other.number){}

