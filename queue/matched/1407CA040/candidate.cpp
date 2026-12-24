#include <memory>
#include <iterator>
#include <new>
struct alignas(8) String_14025D300 {char data[0xB8];
String_14025D300(const String_14025D300&); // 0x000000014025D300
// iblis: differs actual B8 payload copy ctor physical void(dst,src), corroborated matched2A4FD0/2A5F00.
};
struct Object_140548490 {String_14025D300 payload;int id;unsigned char flag;void*handle;Object_140548490(Object_140548490&&other):payload(other.payload),id(other.id),flag(other.flag),handle(other.handle){other.handle=nullptr;}};
void sub_0000000140548490(Object_140548490*,Object_140548490*); // 0x0000000140548490
// Inferred member relocation range; unused physical RCX receiver, source RDX/end R8/output R9 are observed.
struct Mover_1407CA040{Object_140548490* Move(Object_140548490*,Object_140548490*,Object_140548490*);};
// 0x00000001407CA040
Object_140548490* Mover_1407CA040::Move(Object_140548490*first,Object_140548490*last,Object_140548490*out){out=std::uninitialized_copy(std::make_move_iterator(first),std::make_move_iterator(last),out);sub_0000000140548490(out,out);return out;}



