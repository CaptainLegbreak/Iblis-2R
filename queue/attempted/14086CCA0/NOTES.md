
## 2r-n5kt (claude), 2026-12-22 23:51:36Z

0.984 alike, two differences left, both at the push at the end of the loop body:
- the image keeps 0x8000000000000000 in r12 through the loop for the string destructor's test; ours builds it at the test;
- the image sets rcx (the vector) before rdx (the new element).
What helped: the string's capacity as a 63-bit field with a one-bit flag, its destructor reading the pointer into a local
before the allocator call, Full() as an inline member of the vector.
Tried without effect: orders in the string's constructor, mask and sign forms of the flag test, the push through a free
function, a reference, a pointer or an inline helper, a named bool, goto, else-break, a range-for, an index loop.
A continue form keeps the constant in r12 but loses the shared zero register. An inline helper for the loop body stops EnTT's inlining.
