
## 2r-8hy5 (claude), 2026-12-14 07:58:53

Scalar deleting destructor: the destructor body reads the object, then operator delete is inlined with its null test.
Everything matches except the `test reg, reg / je` null test before Free: MSVC drops it in a single unit because the
object was already dereferenced (even the compiler-generated ??_G does). The original kept it, so the body was
inlined across units by LTCG after that pass. Same family as 14061FF60 and 140C6C440 (null-check knowledge).
Tried: char* offsets, a local pointer, a volatile read, a separate inline body, an integer null test, a real class
with a virtual destructor and member operator delete. All drop the test.
