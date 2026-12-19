#include <new>
#include <cstring>
#pragma pack(push,4)
struct Record{char first[0x104];long long sentinel;char tail[0xb4];Record():first{},tail{}{sentinel=-1;}};
#pragma pack(pop)
struct Array{Record*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_00000001402680B0(Array*,unsigned long long); // 0x00000001402680B0
// iblis: differs identical array prefix typed with the concrete448B record.
inline Record* End(Array*a){return a->data+a->size;}
inline void Erase(Array*a,Record*first,Record*last){auto end=End(a);if(first!=last){auto n=end-last;std::memcpy(first,last,n*sizeof(Record));a->size=(first+n)-a->data;}}
// 0x0000000140266360
void sub_0000000140266360(Array*a,unsigned long long required){if(required<a->size)Erase(a,a->data+required,End(a));else if(required>a->size){sub_00000001402680B0(a,required);for(auto p=End(a),end=a->data+required;p!=end;++p)new(p)Record();a->size=required;}}
