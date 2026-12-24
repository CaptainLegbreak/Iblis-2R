// iblis: std:c++17
#include <new>
struct String_1400357E0{char* pData;unsigned long long nSize,nCapacity;char buffer[16];};
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength); // 0x00000001400648B0
struct Result_140B8AC80
{
    unsigned char a[0x10];
    Result_140B8AC80();
    Result_140B8AC80(const Result_140B8AC80& rOther);
};
struct OptionalString_140B8AC80;
Result_140B8AC80 sub_0000000140B8AC80(const OptionalString_140B8AC80& rSource); // 0x0000000140B8AC80
struct Record_14063F090;
Record_14063F090* sub_000000014063F090(Record_14063F090* pThis, const Record_14063F090* pOther); // 0x000000014063F090
struct Object_140481200;
void sub_0000000140481200(Object_140481200* pThis); // 0x0000000140481200
struct alignas(8) Value_140B8AA90{char data[0x120];};
template<class T>struct Optional_140B8AA90{union{T value;};bool engaged;
    Optional_140B8AA90& operator=(const Optional_140B8AA90& other){
        if(other.engaged){if(engaged)value=other.value;else{new(&value)T(other.value);engaged=true;}}
        else if(engaged)engaged=false;
        return *this;}};
struct OptionalValue_140B8AB40{Value_140B8AA90 value;bool engaged;};
void sub_0000000140B8A790(OptionalValue_140B8AB40* pFirst, OptionalValue_140B8AB40* pSecond); // 0x0000000140B8A790
struct Object_140B8AA90{int first,second;String_1400357E0 text;unsigned char name[0x30];Optional_140B8AA90<unsigned long long> id;OptionalValue_140B8AB40 value;Optional_140B8AA90<int> number;
    Object_140B8AA90& sub_0000000140B8AB40(const Object_140B8AA90& other);};
// Copy-assigns the optional-member record built by 0x140B8AA90: the text and name through their assigners, the
// value by copy-and-swap.
// 0x0000000140B8AB40
Object_140B8AA90& Object_140B8AA90::sub_0000000140B8AB40(const Object_140B8AA90& other)
{
    first=other.first;
    second=other.second;
    sub_00000001400648B0(&text,other.text.pData,other.text.nSize);
    new(name) Result_140B8AC80(sub_0000000140B8AC80(*reinterpret_cast<const OptionalString_140B8AC80*>(other.name)));
    id=other.id;
    {
        OptionalValue_140B8AB40 tCopy;
        tCopy.engaged=other.value.engaged;
        if(tCopy.engaged)
            sub_000000014063F090(reinterpret_cast<Record_14063F090*>(&tCopy.value),reinterpret_cast<const Record_14063F090*>(&other.value.value));
        sub_0000000140B8A790(&tCopy,&value);
        if(tCopy.engaged)
            sub_0000000140481200(reinterpret_cast<Object_140481200*>(&tCopy.value));
    }
    number=other.number;
    return *this;
}
