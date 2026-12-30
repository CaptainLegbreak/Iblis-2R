
## 2r-l38k (claude), 2026-12-30 11:42:14Z

## 2r-l38k, 2026-12-30

361 of 361 bytes, 95 instructions; only this and the new tree have rsi and rbp swapped, and `mov r8d,ebx; lea rdx` in the other order. The call arguments' order needs an inline helper that takes the index data by reference (Build), the column number is an int in a one-member struct. A loop of calls in the tree's constructor turns the registers right but is longer; `if (p) new (p) T; return p;` turns them right too but reuses the loop counter's zero. Tried: static function, early return, class operator new, slot by reference.
