#include <new>
struct Element_14057F740{char data[16];};struct Member38_14057E040{Element_14057F740*data;unsigned long long count;long long capacity;};
void sub_000000014057ED20(Member38_14057E040*,Member38_14057E040*); // 0x000000014057ED20
struct Record_1405973C0;
void sub_00000001405973C0(Record_1405973C0*,Record_1405973C0*); // 0x00000001405973C0
struct Record{Member38_14057E040 array;Element_14057F740 storage[4];int flags;unsigned long long value;Record(Record&&other){array.data=storage;array.count=0;array.capacity=0x8000000000000004ull;sub_000000014057ED20(&array,&other.array);flags=other.flags;value=other.value;}};
// Non-original semantic source/destination affine range cursor; real inline4 buffer geometry frommatched57DA40/710BD0.
// 0x00000001405BB5F0
Record* sub_00000001405BB5F0(void*,Record*first,Record*last,Record*out){
    return [first, &last, out]() mutable -> Record*
    {for(;first!=last;++first,++out)new(out)Record(static_cast<Record&&>(*first));sub_00000001405973C0(reinterpret_cast<Record_1405973C0*>(out),reinterpret_cast<Record_1405973C0*>(out));return out;}();
}
