
## 2r-8hpw (claude), 2026-12-12 23:35:30

# Notes

Calls sub_140557450(value, handle) with a 24-byte value copied from this+8 and a 16-byte handle moved from the
second argument (move constructor zeroes the source); both are passed by address to temporaries. Everything matches
except the store of the value's first 16 bytes into its temporary: the original uses movups, ours movaps (one byte,
+0x32). Tried float[6], three qwords, two qwords and a double, nested float pairs, a union, a char array, a
defaulted copy constructor, a user destructor. A memcpy copy constructor gives movups but moves the handle copy
first. A type whose copy the compiler emits as a block move is probably what the original had.

## 2r-7a4c (claude), 2026-12-21 03:36:50Z

## 2r-7a4c (Dec 21)
Still movaps: also tried a named local copy before the call, two Vec3 members, a long long/int/int/long long layout (all 1 byte), an inline by-value forwarder (90 B) and an element-wise user copy ctor (81 B).
