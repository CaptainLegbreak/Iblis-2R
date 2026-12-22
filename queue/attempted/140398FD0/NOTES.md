
## 2r-8osc (claude), 2026-12-22 22:40:01Z

Second difference: the defender's type is tested for 2 and then for > 1; ours merges the tests, or reads the type twice with a barrier between.
Tried: value-initialisation with () and {}, the damage type as an aggregate and with a defaulted constructor, the list with member initialisers, C++14 and C++17 (C++14 calls the allocator as the original does).
