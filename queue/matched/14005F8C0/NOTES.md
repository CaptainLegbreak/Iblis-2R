# 0x14005F8C0

Virtual Clone (slot 1 of the vtable at 0x14162B828; 0x14005F0C0 is slot 5) returning an owner by value through the hidden return slot. Matched as a const member function returning a non-trivial Owner (user dtor) with one return per branch. A free function writing through an out-pointer puts the owner store before the base-vtable lea; that form does not match.
