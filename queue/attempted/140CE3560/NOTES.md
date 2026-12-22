
## 2r-6yyw (claude), 2026-12-22 18:37:12Z

# 0x140CE3560 (2r-6yyw)

Finds the named child widget (UI_FindDescendantByName, name at this+0x18), checks its type
list (Slot11 chain at +0x10) for sub_00000001406C5290's type, and if
sub_0000000140823E40(sub_00000001400A55E0()) returns 0, copies the item's text (selection
string at +0x918 when +0x90E and +0x90F are set, otherwise +0x7A0; the same item as
0x140CCB870) into the 32-byte buffer at setting+0x10 of sub_00000001400A46A0, returns
true, and calls sub_00000001408241E0 on the setting when root+0x1A1 is set. Then calls
slot 1 of the two tagged callbacks at this+0x40 and this+0x68 with the root.
sub_0000000140823E40 is void in the tree but its leftover eax is tested here
(declared int with `iblis: differs`).

candidate.cpp is the same size; 2 bytes differ: the two text loads are
[rdx+rbx(+8)] in ours and [rbx+rdx(+8)] in the original (base and index swapped;
rbx is the widget, rdx the 0x918/0x7A0 offset).

Tried without effect: offset as int, unsigned, long long, size_t; ternary or
if/else; pointer + offset and offset + pointer; &p[offset]; integer arithmetic;
member pointer; typed item struct with a reference ternary; the 0x140CCB870
form (int nOffset, reinterpret_cast, String copy) and an inline Name() method;
widget typed as char*, Widget* or the item; single-exit goto form (fixed the
earlier epilogue duplication). GetText() with a pointer ternary gives lea forms
instead.
