#include <memory>
#include <iterator>
#include <new>
struct alignas(8) Inner_14051EDB0 {char data[0x58];
Inner_14051EDB0(const Inner_14051EDB0&); // 0x000000014051EDB0
// iblis: differs actual B8 payload copy ctor physical void(dst,src), corroborated matched2A4FD0/2A5F00.
};
struct Object_1405B6FD0 {int id;Inner_14051EDB0 payload;void*value;void*handle;Object_1405B6FD0(Object_1405B6FD0&&other):id(other.id),payload(other.payload),value(other.value),handle(other.handle){other.handle=nullptr;}};
void sub_00000001405B6FD0(Object_1405B6FD0*,Object_1405B6FD0*); // 0x00000001405B6FD0
// iblis: differs this unit's own view of the types; same registers and sizes
// Inferred member relocation range; unused physical RCX receiver, source RDX/end R8/output R9 are observed.
struct Mover_1408C19A0{Object_1405B6FD0* Move(Object_1405B6FD0*,Object_1405B6FD0*,Object_1405B6FD0*);};
// 0x00000001408C19A0
Object_1405B6FD0* Mover_1408C19A0::Move(Object_1405B6FD0*first,Object_1405B6FD0*last,Object_1405B6FD0*out){out=std::uninitialized_copy(std::make_move_iterator(first),std::make_move_iterator(last),out);sub_00000001405B6FD0(out,out);return out;}
