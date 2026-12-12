
## 2r-5d28 (claude), 2026-12-12 22:50:06

LTCG register knowledge: the original calls sub_A185A0 without setting rcx after sub_A47F50, so link-time codegen knew rcx (the object) survives sub_A47F50; per-unit compile has to keep the object in a callee-saved register (72 B vs 59).
