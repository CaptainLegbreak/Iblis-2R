# 0x1414B6050

Constructor of the object whose destructor is 0x1414B6120: sets the vtable and the owned object, empties the byte vector, then move-assigns (0x14146AE80) the bytes 0x1414CFD40 makes from the owned object's text (vtable slot 7, string by value). Matches with the call through the member pOwned, a real constructor, and the vector dtor clearing end, capacity, then begin.
