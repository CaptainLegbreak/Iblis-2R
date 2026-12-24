#include <new>
#include <cstring>
struct Record{unsigned char bytes[140];};struct Array{Record*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_00000001402081E0(Array*,unsigned long long); // 0x00000001402081E0
// iblis: differs concrete record140B array shares the verified prefix.
inline Record* End(Array*a){return a->data+a->size;}
inline void Erase(Array*a,Record*first,Record*last){auto end=End(a);if(first!=last){auto n=end-last;std::memcpy(first,last,n*sizeof(Record));a->size=(first+n)-a->data;}}
// 0x0000000140206B60
void sub_0000000140206B60(Array*a,unsigned long long required){if(required<a->size)Erase(a,a->data+required,End(a));else if(required>a->size){sub_00000001402081E0(a,required);for(auto p=End(a),end=a->data+required;p!=end;++p)new(p)Record();a->size=required;}}
