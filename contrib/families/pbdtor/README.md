# Protobuf message destructors

`gen_mdtor.py <VA> a` and `... b` write `work/<VA>/ma.cpp` and `mb.cpp` for a generated message's destructor, plain or
scalar deleting: strings, raw arrays, sub-messages, repeated fields and unknown fields, in the original's order. Copy the
one `match.py` calls EQUAL to `candidate.cpp`. 39 functions of 198 to 480 bytes came out of it.

Open: 14 plain destructors of 158 bytes with one string (0x14112D4B0, ...) and 0x1406C3550, 0x14122E850, 0x14122F940.
There the vtable is stored between the first compare and its branch; `b` stores it one instruction earlier, `a` swaps
rsi and rdi. A real virtual destructor gives the same code as `b`. Not handled: messages with members whose destructors
were inlined.
