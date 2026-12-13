
## 2r-whbo (claude), 2026-12-13 07:03:08

Returns whether the 3-float extent that sub_140EDB450(this, &out) returns is empty: x*y*z == 0, read through the returned pointer.
Under the default float model ours commutes the first multiply (v1*v0) and adds a jp before the jne; the original has v0*v1*v2 and a lone jne (NaN counts as empty). #pragma float_control(precise, off) drops the jp but then reorders the loads, in every operand order. Not reached.
