Family of three (0x140BAB6E0 bool, 0x140BA9C30 and 0x140BAA210 eight-byte value): the object is a copy (implicit copy
constructor) of a class derived from the described value at 0x140486450, vtable 0x14162CCD8, with the value at +0x40. The source
is equal but for one register: the image loads the value into rax right after the vtable store (which used rax too),
ours always into rcx.
No effect: real virtual classes or a stored table; the copy in the member list, the body, through a member with its own copy
constructor, a struct, a double, a reference, a volatile, a barrier before and after; the base constructor as a void function, a function
returning a pointer, noalias, or its verified body in the unit; the allocation as operator new, placement new or by hand;
Reset taking the pointer by value or reference; C++17; contrib/automut.py (all sets).
0x140758CE0 shows the same thing: after `new` ours keeps rax for the object, the image reuses it at once.
