
## 2r-gg31 (claude), 2026-12-13 00:34:33

Not attempted beyond a stub. The function builds an exception object on a /GS-protected
stack buffer from a virtual call's result and the code argument, then calls
_CxxThrowException with a ThrowInfo in .rdata. Matching it needs a C++ throw whose
compiler-made ThrowInfo/TypeDescriptor symbols line up with the original's; no
verified unit has a throw site to copy from yet.
