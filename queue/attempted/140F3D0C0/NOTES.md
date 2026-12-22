
## 2r-iyeu (claude), 2026-12-22 09:23:15Z

The listener that drops a cache entry when a resource goes (family 140F83970, 140FA9830, 14108D6B0, 141099AF0). Structure is settled: lazy type id, counted reference on argument 4, lock at +8, map at +0x30 {count, buckets, first}, iterator holding its own copy of buckets and count, entry {next +10, name +20, resource +30, uses +38}, name assigned through 14061D0E0, erase through 140F3DB20, then name, lock and resource released. Three differences are left and look like one cause: (1) the original's loop end falls into the name's null test, ours jumps past it because the name is known null there, which moves the -1 constant above the loop and costs a saved register; (2) uses is decremented and compared in memory, ours keeps it in a register (a compiler barrier on both sides of the decrement gives the original form, but was only a probe); (3) the last free hook call is a tail call in the original. No loop alignment either: together these look like code built for size, which is closed to new use, so that was not used. About 450 forms of the name's constructor, destructor, end test, loop, inlined body and C++17 were tried without effect on (1).

## 2r-uct3 (claude), 2026-12-22 14:11:43Z

# 0x140F3D0C0, third pass (2r-uct3)

Only ran contrib/barriers.py over every statement (175 compiles): no gain on the best source. The three open points in
2r-iyeu's notes stand, and all three are what the compiler does when it builds a function for size (no loop alignment,
memory decrement and compare, jump into a shared null test).
