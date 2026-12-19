#include <algorithm>
#include <functional>
struct Value{unsigned key;unsigned payload[4];bool operator<(const Value&other)const{return key<other.key;}};
// 0x0000000140420060
void sub_0000000140420060(Value*first,long long hole,long long length,Value&& value){long long top=hole;long long child=2*hole+2;while(child<length){if(first[child]<first[child-1])--child;first[hole]=std::move(first[child]);hole=child;child=2*child+2;}if(child==length){first[hole]=std::move(first[child-1]);hole=child-1;}while(hole>top){long long parent=(hole-1)>>1;if(!(first[parent]<value))break;first[hole]=std::move(first[parent]);hole=parent;}first[hole]=std::move(value);}
