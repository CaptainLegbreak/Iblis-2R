Lesson (blz::function functor copy slots, vtable slots 3 and 4, identical bodies folded): the original stores the
base functor vtable 0x141717548, copies the captures, then stores the functor's own vtable. Hand-written stores lose
the first one to dead-store elimination; a `const void* volatile pVTable` member keeps both stores in source order
and is byte-equal (also 0x14111B8D0, 0x14111B900, 0x14111CE20, 0x1410ECC10, 0x14111BAA0 with 16-byte captures,
which copy with movups as a plain struct assignment).
