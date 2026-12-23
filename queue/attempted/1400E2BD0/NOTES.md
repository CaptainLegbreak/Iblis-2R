
## 2r-8osc (claude), 2026-12-23 23:04:10Z

Logic complete (Codex GFX_GetUnitCelOffsets). The weapon class code shares the class id's stack slot (-39h). Left: the component parameter stays in its home slot in the original (r14 is never used), ours keeps it in a register, which moves all the others. Tried: struct parameter, reading through its address, four orders for the mode, asmclimb.
