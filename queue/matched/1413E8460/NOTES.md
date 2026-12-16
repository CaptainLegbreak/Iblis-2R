# 1413E8460 lessons
- Factory for a 0x58 object: vtable, empty short string at +8, zeroed tail.
- With the string built by its own constructor (member init) the vtable store landed after it; constructing the string in the body after the vtable store (an inline Init) gave the original order.
