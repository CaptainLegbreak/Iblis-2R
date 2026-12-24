#include <algorithm>
#include <cstring>
struct Record{int a,b,c,priority;};struct Array{Record*data;unsigned long long size;};
inline Record* End(Array*a){return a->data+a->size;}
inline void Erase(Array*a,Record*first,Record*last){auto end=End(a);if(first!=last){auto n=end-last;std::memcpy(first,last,n*sizeof(Record));a->size=(first+n)-a->data;}}
// non-original: explicit pre-increment search iterator models the observed remove algorithm's next cursor.
template<class Predicate>inline Record* Remove(Record*first,Record*last,Predicate predicate){while(first!=last){auto next=first+1;if(predicate(*first)){for(;next!=last;++next)if(!predicate(*next))*first++=*next;return first;}first=next;}return first;}
// 0x0000000140282180
void sub_0000000140282180(Array*a,int threshold){auto end=End(a);auto first=Remove(a->data,end,[threshold](const Record&r){return r.priority<threshold;});Erase(a,first,end);}
