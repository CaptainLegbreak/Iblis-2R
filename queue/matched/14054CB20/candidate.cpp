#include <new>
struct Element_140510D30{char data[16];};struct Member38_14050F630{Element_140510D30*data;unsigned long long count;long long capacity;};
void sub_0000000140510310(Member38_14050F630*,Member38_14050F630*); // 0x0000000140510310
struct Record_140528A90;
void sub_0000000140528A90(Record_140528A90*,Record_140528A90*); // 0x0000000140528A90
struct Record{Member38_14050F630 array;Element_140510D30 storage[4];int flags;unsigned long long value;Record(Record&&other){array.data=storage;array.count=0;array.capacity=0x8000000000000004ull;sub_0000000140510310(&array,&other.array);flags=other.flags;value=other.value;}};
// Non-original semantic source/destination affine range cursor; real inline4 buffer geometry frommatched57DA40/710BD0.
// 0x000000014054CB20
Record* sub_000000014054CB20(void*,Record*first,Record*last,Record*out){
    return [first, &last, out]() mutable -> Record*
    {for(;first!=last;++first,++out)new(out)Record(static_cast<Record&&>(*first));sub_0000000140528A90(reinterpret_cast<Record_140528A90*>(out),reinterpret_cast<Record_140528A90*>(out));return out;}();
}
