
## 2r-m2zg (claude), 2026-12-22 08:14:31Z

EnTT 3.6 `internal::getter<Type, &Type::bool_member>` with `type_seq<Type>::value()` inlined (the guard) and `type_hash`
called (0x1405D0BC0).

- The real header (`entt/entt.hpp`, C++17, `type_hash` specialised to call 0x1405D0BC0) gives everything including the stack
  slots, except the any-op 8 call: 3 bytes longer (`mov rax,[rdi]` early, then `call rax`, where the image calls through memory).
  A function-local static in a C++17 unit turns every indirect call through memory into a load and a register call; the same source as C++14 calls through memory.
  EnTT needs C++17, so the function was written out by hand as C++14.
- The C++14 candidate (saved here) has the right size, 28 bytes differ: the two meta_any temporaries have each other's stack
  slot (the image has the empty one at the lower address, sharing it with the find_if key), and `mov rdx,rbx` comes one
  store later in the inlined move constructor.
- The stored type info needs a slot of its own: declared at function level, not zeroed there, constructed in place in the
  inlined try_cast. Declared inside try_cast it shares the empty any's slot and the frame is 0x20 too small.
- The slots depend on which any the key shares with. A key that is a named local gives the right slots, but then the type info
  is read once (18 bytes too short). Turning the ternary round only swaps the two destructor flags.
- Tried without effect: noexcept, find_if as template with a lambda, the body of 0x140548C50 in the unit, a union for the storage,
  extra stores in either constructor, any_cast as its own function.
