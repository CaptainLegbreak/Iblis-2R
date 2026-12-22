
## 2r-6yyw (claude), 2026-12-22 09:03:11Z

# 2r-6yyw, Dec 22
EnTT const registry view with two components and one exclude: view<A, B>(exclude<C>), A = type 0x1405BA0B0 (0x14059BEB0 in the twin 0x1408B0E30),
B = 0x1401B4200, excluded C = 0x1405BA770 (assured first: arguments are evaluated right to left). Built from the
verified three-component 0x1408B0FB0: pools tuple<A,B> at 0 (MSVC lays the tuple out last element first), filter
tuple<C> at 0x10, leading pool at 0x18 = smaller of A and B. Same length (382); only rsi/rdi are swapped (26 bytes).
Tried the default view with every member value-initialised, plain locals for the three assures, `!= nullptr` folds.
