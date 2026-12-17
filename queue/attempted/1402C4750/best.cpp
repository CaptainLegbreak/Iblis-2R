// iblis: std:c++17
#include <memory>
#include <new>
// Non-original opaque element extent and ordinary copy-constructor boundary inferred from each complete object-copy call.
struct Value{char bytes[0x3e0];Value(const Value&); // 0x00000001402C6DE0
};struct IAllocator_415AEB00{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Array{Value* data;unsigned long long count;unsigned long long capacity;Array(const Array&);};
// 0x00000001402C4750
Array::Array(const Array& other):data(nullptr),count(0),capacity(0){const Value* first=other.data;auto end=first+other.count;auto length=end-first;auto allocator=sub_0000000140BB4BD0();auto out=(Value*)allocator->Allocate(length*sizeof(Value),16);data=out;capacity=(unsigned long long)length&0x7fffffffffffffffULL;while(first!=end){new(out++)Value(*first++);}count=length;}



