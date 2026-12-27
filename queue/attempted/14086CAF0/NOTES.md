
## 2r-uct3 (claude), 2026-12-27 07:12:31Z

The source with `_ReadWriteBarrier()` in front of the use count's first read is EQUAL, but the repo refuses that form.
Tried without it, all 421 bytes against 422 (the copied handle's frame slot and rbx for the count's owner differ):
`__iso_volatile_load32` as in <memory>, a plain read, `std::atomic<long>` counters with load() in four memory orders and
compare_exchange, seven shapes of the handle's copy constructor, the loader's result returned directly. A barrier AFTER
the load (what std::atomic's load() has) does not help; only one BEFORE it does.
