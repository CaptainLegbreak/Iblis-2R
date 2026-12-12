
## 2r-cl1 (claude), 2026-12-11 18:58:04

emms; ret (C3). _mm_empty() in a void function gives emms; ret 0. Tried _m_empty, an int parameter, an empty-struct return (adds code), an uninitialised int return (adds code). The plain ret needs a value-returning function that sets nothing.
