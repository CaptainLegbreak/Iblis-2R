#include <new>
#include <cstring>
struct Record{unsigned char bytes[232];};struct Array{Record*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_0000000140267770(Array*,unsigned long long); // 0x0000000140267770
// iblis: differs Same first three array fields and count ABI as submitted Grow specialization; concrete record extent follows target stride.
inline Record* End(Array*a){return a->data+a->size;}
inline void Erase(Array*a,Record*first,Record*last){auto end=End(a);if(first!=last){auto n=end-last;std::memcpy(first,last,n*sizeof(Record));a->size=(first+n)-a->data;}}
// 0x00000001402660B0
void sub_00000001402660B0(Array*a,unsigned long long required){if(required<a->size)Erase(a,a->data+required,End(a));else if(required>a->size){sub_0000000140267770(a,required);for(auto p=End(a),end=a->data+required;p!=end;++p)new(p)Record();a->size=required;}}
