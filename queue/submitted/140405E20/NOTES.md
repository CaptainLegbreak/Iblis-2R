blz::function CopyTo/MoveTo (vtable 0x141717548 stored, captures copied, derived vtable stored): the callable is a
second base of the implementation object, so its captures are copied between the two vtable stores. The destination is
a reference (no null check on the placement new), and the callable needs a written copy constructor over a captures
struct; an implicit copy lets the last vtable store move above the last movups. Vtable slots: 0 deleting destructor,
1 invoke, 2 type info (size, alignment), 3 CopyTo, 4 MoveTo (often the same address as CopyTo), 5 get callable.
Two overrides of one name need one marker each: name them with their class in friend declarations.
