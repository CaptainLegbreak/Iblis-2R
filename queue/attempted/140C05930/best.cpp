// iblis: std:c++17
#include <new>
struct String_140035890{char* pData;unsigned long long nSize,nCapacity;char buffer[16];};
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength); // 0x0000000140069E00
struct Result_140C05A70
{
    unsigned char a[0x10];
    Result_140C05A70();
    Result_140C05A70(const Result_140C05A70& rOther);
};
struct OptionalString_140C05A70;
Result_140C05A70 sub_0000000140C05A70(const OptionalString_140C05A70& rSource); // 0x0000000140C05A70
struct Record_1406AE850;
Record_1406AE850* sub_00000001406AE850(Record_1406AE850* pThis, const Record_1406AE850* pOther); // 0x00000001406AE850
struct Object_14008B440;
void sub_000000014008B440(Object_14008B440* pThis); // 0x000000014008B440
struct alignas(8) Value_140C05880{char data[0x120];};
template<class T>struct Optional_140C05880{union{T value;};bool engaged;
    Optional_140C05880& operator=(const Optional_140C05880& other){
        if(other.engaged){if(engaged)value=other.value;else{new(&value)T(other.value);engaged=true;}}
        else if(engaged)engaged=false;
        return *this;}};
struct OptionalValue_140C05930{Value_140C05880 value;bool engaged;};
void sub_0000000140C04E40(OptionalValue_140C05930* pFirst, OptionalValue_140C05930* pSecond); // 0x0000000140C04E40
struct Object_140C05880{int first,second;String_140035890 text;unsigned char name[0x30];Optional_140C05880<unsigned long long> id;OptionalValue_140C05930 value;Optional_140C05880<int> number;
    Object_140C05880& sub_0000000140C05930(const Object_140C05880& other);};
// Copy-assigns the optional-member record built by 0x140C05880: the text and name through their assigners, the
// value by copy-and-swap.
// 0x0000000140C05930
Object_140C05880& Object_140C05880::sub_0000000140C05930(const Object_140C05880& other)
{
    first=other.first;
    second=other.second;
    sub_0000000140069E00(&text,other.text.pData,other.text.nSize);
    new(name) Result_140C05A70(sub_0000000140C05A70(*reinterpret_cast<const OptionalString_140C05A70*>(other.name)));
    id=other.id;
    {
        OptionalValue_140C05930 tCopy;
        tCopy.engaged=other.value.engaged;
        if(tCopy.engaged)
            sub_00000001406AE850(reinterpret_cast<Record_1406AE850*>(&tCopy.value),reinterpret_cast<const Record_1406AE850*>(&other.value.value));
        sub_0000000140C04E40(&tCopy,&value);
        if(tCopy.engaged)
            sub_000000014008B440(reinterpret_cast<Object_14008B440*>(&tCopy.value));
    }
    number=other.number;
    return *this;
}
