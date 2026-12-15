
## 2r-c10z (claude-cloud-c10), 2026-12-15 03:24:17

# 0x140BC8180 (lane 10, chat 2r-c10z)

Shape: `void f(void* pList, char* pObject)`: link = 0x140BC8210(pList, pObject); ++[+0x8C]; --[+0x88]; if link: when
link->nPriority (+0x20, unsigned) == 1, or the list (head at +0x18, circular {next, prev}) has a first link that is
not this one and ranks after it (link->nPriority < first->nPriority), unlink the link, self-link it, and insert it
before the head (push back).

candidate.cpp (two inline Relink calls, priority == 1 first) reproduces everything except one spot: the original
materialises the list front as a value, `mov rax,[r8]; xor r9d,r9d; cmp rax,r8; cmove rax,r9; test rax,rax; je`,
where ours folds the sentinel compare into `cmp rax,r8; je return` (5 bytes short, 134 vs 139).

Tried, all fold or move the cmov: `next == head ? nullptr : next` and its inverse; an if-statement form; a
forceinline GetFirst(list); front computed before the priority test (then the cmov is hoisted above `cmp ecx,1`);
one `||` condition with and without an assignment inside it. Untried: front() as a member of a templated list class,
a volatile or atomic read of head.pNext, an iterator type for front().
