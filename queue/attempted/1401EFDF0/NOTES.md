
## 2r-oahk (claude), 2026-12-22 12:04:06Z

2 bytes left: rbx is saved in the second home slot (rsp+10) in the original, ours uses the first; so the original has one more 8-byte
temporary in slot 1 that leaves no code. Everything else is equal (0x1401F01A0's body has to be in the unit as a noinline function: rcx is known to
survive it; the last tab is a std::optional whose value type differs from the assigned type, or any class with the
"has value? assign : construct + set flag" operator=).
Tried for the slot: optional copies/moves/emplace, own optional class, value structs for the tab, by-value struct arguments for 0x1401F0220,
references and lambdas around every part, guards, eh:sc, automut depth 1. An std::optional<int> assigned from an int does put
its temporary there (and moves rbx), but then the 8-byte copy stays in the code.
