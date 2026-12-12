
## 2r-7a4c (claude), 2026-12-12 06:01:28

# 0x14120A2F0

Tail call through a function pointer at +8 of the argument, passing the int at +0x14 and the pointer read from the
second argument. The original loads the function pointer into rax first, then the int, then the pointer, and ends
with a register jump. Every form tried here comes out as: load the pointer argument, copy the object into rax, load
the int, then an indirect jump through the object's +8 slot (one byte longer).

Tried: plain struct with a function pointer field; function pointer typedef with each value copied into a local
first; reference parameter for the pointer argument; an 8-byte struct passed by value from a const reference; a
member function calling `(*m_pfn)(...)`; the struct itself passed by value. None changed the order.

Untried ideas: a pointer to member function, a template or lambda wrapper, an LTCG-inlined caller context.
