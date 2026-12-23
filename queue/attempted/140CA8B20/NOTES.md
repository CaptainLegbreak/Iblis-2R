
## 2r-8osc (claude), 2026-12-23 18:53:18Z

The chronicle panel's input handler: back (0x17), select (0), and 7 and 8, which it swallows while the rewards are open. Everything but the one place is equal.
What got it there: the events in blocks of the target itself (they share a stack slot), the two strings and the last index declared at the top of it (they don't); an empty loop after the first load,
and one before std::min's result is read (keeps the address and the cmovge).
With `return pList;` inside the walk the final null test is threaded away in every form tried (> nullptr, holds, a struct, an out parameter, int flags, gotos); with the test after the walk it is a cmov.
