#include <memory>
#include <iterator>
#include <new>
struct alignas(8) Inner_1404B0A80 {char data[0x58];
Inner_1404B0A80(const Inner_1404B0A80&); // 0x00000001404B0A80
// iblis: differs actual B8 payload copy ctor physical void(dst,src), corroborated matched2A4FD0/2A5F00.
};
struct Object_140548500 {int id;Inner_1404B0A80 payload;void*value;void*handle;Object_140548500(Object_140548500&&other):id(other.id),payload(other.payload),value(other.value),handle(other.handle){other.handle=nullptr;}};
void sub_0000000140548500(Object_140548500*,Object_140548500*); // 0x0000000140548500
// iblis: differs this unit's own view of the types; same registers and sizes
// Inferred member relocation range; unused physical RCX receiver, source RDX/end R8/output R9 are observed.
struct Mover_1408504A0{Object_140548500* Move(Object_140548500*,Object_140548500*,Object_140548500*);};
// 0x00000001408504A0
Object_140548500* Mover_1408504A0::Move(Object_140548500*first,Object_140548500*last,Object_140548500*out){out=std::uninitialized_copy(std::make_move_iterator(first),std::make_move_iterator(last),out);sub_0000000140548500(out,out);return out;}
