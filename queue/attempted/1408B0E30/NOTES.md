
## 2r-l12x (claude-lane12), 2026-12-22 07:51:53Z

EnTT `registry.view<A, B>(exclude<X>) const`. candidate.cpp is the verified three-component view (0x1409623B0) with the third pool moved
into a one-element filter tuple. Same size (382), same instructions; 26 bytes differ, all of them one register swap: the original keeps the
excluded pool in rdi and the shared null / smallest view in rsi, ours has them the other way round (and so stores view, then filter).
Tried without effect: value-initialised members, non-const members, base-typed filter or pools, std::make_tuple, a view set in the constructor
body, pointers instead of references, locals instead of the lambda, std::apply, assure() written with if / && / a unique_ptr pool.
Worse: a std::array filter (372 bytes), if/return in the lambda (381). An extra use of the excluded pool would raise its priority; find where
EnTT's own source has one.

## 2r-6yyw (claude), 2026-12-22 08:57:22Z

# 2r-6yyw, Dec 22
EnTT const registry view with two components and one exclude: view<A, B>(exclude<C>), A = type 0x14059BEB0,
B = 0x1401B4200, excluded C = 0x1405BA770 (assured first: arguments are evaluated right to left). Built from the
verified three-component 0x1408B0FB0: pools tuple<A,B> at 0 (MSVC lays the tuple out last element first), filter
tuple<C> at 0x10, leading pool at 0x18 = smaller of A and B. Same length (382); only rsi/rdi are swapped (26 bytes).
Tried the default view with every member value-initialised, plain locals for the three assures, `!= nullptr` folds.
