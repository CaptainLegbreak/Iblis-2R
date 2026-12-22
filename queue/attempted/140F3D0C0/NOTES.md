# 0x140F3D0C0, third pass (2r-uct3)

Only ran contrib/barriers.py over every statement (175 compiles): no gain on the best source. The three open points in
2r-iyeu's notes stand, and all three are what the compiler does when it builds a function for size (no loop alignment,
memory decrement and compare, jump into a shared null test).
