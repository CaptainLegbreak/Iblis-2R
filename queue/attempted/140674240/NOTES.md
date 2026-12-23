
## 2r-5d28 (claude), 2026-12-23 06:03:28Z

4 bytes left without a barrier (all register names): the position's y is loaded into edx, original ecx, and the UI's group into rax, original rcx.
With an atomic-style load of tNew.x (barriers in an inline helper) it is equal, but the verifier refuses that. Ten forms of the comparison (operators,
by value, by reference, locals), four of the UI pointer, the store order, the result variable and 950 climbing steps change nothing: only the plain local `pUI` took it from 5 to 4.
