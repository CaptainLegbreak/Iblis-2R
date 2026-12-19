
## 2r-8hy5 (claude), 2026-12-14 08:34:37

## 2r-8hy5
- shared_ptr move assignment. Weak decrement as `long n = _InterlockedExchangeAdd(&nWeaks,-1); if (n - 1 == 0)` gives the lea/test form (plain _InterlockedDecrement folds to cmp 1). Store pThis->pObject before reading the old rep. 22 bytes left: rbx/rdi swapped (original keeps this in rbx, the old rep in rdi). Tried a result local, the release inlined by hand, a temp holder.

## 2r-uct3 (claude), 2026-12-19 23:39:34

## 2r-uct3, Dec 19
Swap still there (this in rdi, old count in rbx; the original has them the other way). Tried: the STL form (construct a temporary from the right side, swap with *this, let its destructor release), a release-guard struct holding the old count, a member operator= with the same temporary-and-swap body, and reading the old count before the stores (worse, 25 bytes).
