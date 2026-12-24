
## 2r-l37k (claude), 2026-12-24 08:02:55Z

# 0x140535BE0 EnTT view each: 12 bytes off (2r-l37k)

candidate.cpp is the explicit instantiation `basic_view<entity, exclude_t<>, const Event_140535BE0 (0xD0), Tag_140535BE0
(empty)>::each(Visit)`, built from Source/Include/entt like 0x140535D70. The visit is the 0x18-byte owner of 0x14053ACD0
and calls it with (owner, unused, &event).

What it took: `const` on the event type (without it the driver loop reads the event straight from the packed array; the
image looks it up through the sparse set in both loops); `__declspec(noalias)` on 0x14053ACD0 (without it the two copies
of the visit get two stack slots, frame 0x60; the image shares rsp+0x20, frame 0x40); no entity in the visit's
arguments (rdx is the dropped argument).

Left: the setup of the dropped second argument (`xor edx, edx`, removed by match.py through the table) changes the
schedule in the second loop: ours `mov eax; xor edx; imul r8; lea rcx`, image `mov eax; lea rcx; imul r8`. Tried: other
values for the argument (1, a global, &visit, the event, this: larger or the same), an uninitialised local (worse), a
member call, std::apply overload vs inline operator(), copy/move constructors, a destructor, `const Tag`.
