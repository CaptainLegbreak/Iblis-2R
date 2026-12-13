
## 2r-lym7 (claude), 2026-12-13 01:39:26

# 140C6D730

shared_ptr reset; the weak-count decrement compiles to cmp edi,1 here, the original uses lea eax,[rdi-1]; test. Tried _InterlockedDecrement, ExchangeAdd-1, unsigned counts and early-return forms.
