# 0x141427A20

Constructor of the object whose destructor is 0x141427AF0: sets the vtable and the owned object, empties the byte vector, then move-assigns (0x1413DC840) the bytes 0x141441710 makes from the owned object's text (vtable slot 7, string by value). Matches with the call through the member pOwned, a real constructor, and the vector dtor clearing end, capacity, then begin.
