
## 2r-n5kt (claude), 2026-12-22 22:29:51Z

std::vector<T>::_Emplace_reallocate<>() with the element (0x54 bytes) made in place. Everything matches but the order of the
stores in the element's constructor. The original stores the fields in address order, 0x48 (12 bytes, copied from the constant
at 0x141651040) before 0x40 and 0x44, zero in ecx; 0x3D is a byte store and 0x3E a word. The global must be declared extern.
A by-value Vec3 parameter with that default moves the load up front but its stores too; copying it member by member leaves the
load at the end. Tried: init list, body, default member values, a constructor with all the fields as parameters.
