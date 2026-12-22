// iblis: std:c++17
#include <new>
#include <string.h>
using U64=unsigned long long;
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x140BB4BD0
// non-original physical Allocate-slot interface retains canonical accessor declaration.
struct VA{virtual void S0();virtual void*Allocate(U64,U64);};
struct Pair{int index,total;};
struct Array{Pair*data;U64 size;U64 capacity:63;U64 notOwned:1;void Reserve(U64 required){if(required>capacity){U64 delta=required-capacity;auto half=capacity>>1;U64 grow=(capacity+half>=required)?half:delta;U64 next=capacity+grow;const U64& rNext = next;
capacity=rNext;auto a=sub_0000000140BB4BD0();auto fresh=static_cast<Pair*>(reinterpret_cast<VA*>(a)->Allocate(rNext*sizeof(Pair),16));auto dest=fresh;for(auto first=data,last=first+size;first!=last;++first,++dest)new(dest)Pair(*first);if(!notOwned){auto old=data;sub_0000000140BB4BD0()->Free(old);}data=fresh;notOwned=0;}}void Append(const Pair&value){auto index=&value-data;if(size==capacity)Reserve(capacity+1);auto dest=data+size;if((U64)index<size)new(dest)Pair(data[index]);else new(dest)Pair(value);++size;}};
struct Entry{short kind;char gap2[18];int weight;};struct Input{char prefix[8];Entry entries[8];};
// non-original byte cursor observes the actual weight field and preceding kind within the input object representation, with native24B record stride.
// 0x1402D3830
int sub_00000001402D3830(Input*input,Array*out){int total=0;Pair value;Input* const& rInput = input;
auto cursor=reinterpret_cast<const char*>(rInput)+0x1c;for(unsigned i=0;i<8;++i,cursor+=24){short kind;memcpy(&kind,cursor-20,2);if(kind>=0){int weight;memcpy(&weight,cursor,4);if(weight<1)weight=1;total+=weight;value.index=(int)i;value.total=total;out->Append(value);}}return total;}
