
## 2r-uct3 (claude), 2026-12-23 05:59:55Z

Second look from another chat. The logic in best.cpp is right; only registers and spills differ.

- The original loads the id pointer once (`pIds = pAttributes->tIds.pIds`) and steps it (`add rbx, 4`), with the pointer itself spilled at every step; it also spills the count, the flags, the context and the sampler. It keeps nIndex in esi and nLast in edi. best.cpp re-reads the pointer through the attributes instead.
- 36 forms tried with a named pointer (indexed and stepped), three load orders, three forms of the output slice (named, inside the call, plain address in the else branch): all give 964 to 984 bytes, because the pointer then wins a register and nLast and nIndex are spilled.
- In the original the output slice's address is computed in each branch in the first run, and before the test in the second.
