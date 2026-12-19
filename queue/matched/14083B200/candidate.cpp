#include <memory>
#include <iterator>
#include <new>
struct alignas(8) Payload_1402A5F00 {char data[0xB8];
Payload_1402A5F00(const Payload_1402A5F00&); // 0x00000001402A5050
// iblis: differs actual B8 payload copy ctor physical void(dst,src), corroborated matched2A4FD0/2A5F00.
};
struct Object_1405B6F60 {Payload_1402A5F00 payload;int id;unsigned char flag;void*handle;Object_1405B6F60(Object_1405B6F60&&other):payload(other.payload),id(other.id),flag(other.flag),handle(other.handle){other.handle=nullptr;}};
void sub_00000001405B6F60(Object_1405B6F60*,Object_1405B6F60*); // 0x00000001405B6F60
// Inferred member relocation range; unused physical RCX receiver, source RDX/end R8/output R9 are observed.
struct Mover_14083B200{Object_1405B6F60* Move(Object_1405B6F60*,Object_1405B6F60*,Object_1405B6F60*);};
// 0x000000014083B200
Object_1405B6F60* Mover_14083B200::Move(Object_1405B6F60*first,Object_1405B6F60*last,Object_1405B6F60*out){out=std::uninitialized_copy(std::make_move_iterator(first),std::make_move_iterator(last),out);sub_00000001405B6F60(out,out);return out;}



