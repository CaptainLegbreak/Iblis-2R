
## 2r-gg31 (claude), 2026-12-13 01:40:58

# 0x1415BE6A0

Every byte matches except the order of two instructions at the loop's end: the original does
`mov rbx, rdi; mov [head], rbx`, ours `mov [head], rdi; mov rbx, rdi`. Tried: store after reassign,
chained assignment in a do-while, a for loop, an early break, and the head and count as one struct global.
The compiler copy-propagates every time.
