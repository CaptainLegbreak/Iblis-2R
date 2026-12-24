# 0x140508330 — swap-remove an element from the vector at Owner+0x38

Moves the last 0x18-byte element into slot nIndex, then destroys the last element and shrinks the vector.
Each element owns an item released through 0x1408DF3D0, plus three ints.

Key: the owned pointer has to be its own member type with a move constructor/assignment and destructor;
the Element's defaulted move constructor then zeroes the source pointer before the three int loads, which
is the original's order. Writing the move constructor by hand on the Element lets the scheduler hoist the
int loads above the zero store.
