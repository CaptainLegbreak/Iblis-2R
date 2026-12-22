Growth to `max(max(cap + cap/2, n), 8)`: the count goes into an inlined Reallocate(size_t) - the 64-bit parameter is what
gives the image's second register copy (`mov edx, r9d` ... `mov r15d, r9d`). The constant 8 shared by the minimum and r8 is the
allocator call's third argument (the alignment): a volatile register set early and never "used" before a virtual call is an argument.
