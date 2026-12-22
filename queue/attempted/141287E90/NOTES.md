
## 2r-m2zg (claude), 2026-12-22 08:14:52Z

protobuf_AssignDesc for a message with a oneof (the offsets table is a function-local static built at run time).

- C++14: in a C++17 unit any function-local static turns the calls through memory into a load and a register call.
- MSVC makes the table static data, with no guard, when all its initialisers fold. `(_ReadWriteBarrier(), offsetof expression)`
  in the first run-time element keeps the guard and gives the same `movdqa` of a constant and `movdqu`.
- What is left in the candidate: the pool pointer is in rdx where the image has rax (about 5 instructions); store order in the
  inlined reflection constructor is right with the pool read into a local first and the factory call inside the constructor.
- The first three offsets are constants, so the compiler puts them in the table's static data. The image's .data is all
  zero there, so this function can't compare equal until that is handled, whatever the source. 0x1411C6390 is the same
  function with a table that is all run-time, and doesn't have the problem.
