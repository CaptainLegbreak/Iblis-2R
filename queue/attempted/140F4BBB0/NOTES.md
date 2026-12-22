
## 2r-8hy5 (claude), 2026-12-22 11:08:43Z

# 140F4BBB0 (2r-8hy5)
SetShape(const Ref& shape) on an owner with points at +0x38 / +0x48 and an int at +0x58: takes a counted reference (refs +8,
vtable slot 0 Destroy(0), free hook g_141DE7278 else sub_1407E3030), builds a local array of two vectors (ctor sub_1403264A0,
array-ctor loop of 2), copies the shape's two points (8+4 byte copies, so struct copies) into it and on to the owner, releases;
then a second reference for +0x58; then sub_140F6AE90(this, shape). /GS and EH both handlers.
best.cpp is 319 vs 296: our RAII reference spills its pointer to the frame for unwinding and keeps `&p->nRefs` in a register
on the second reference (`lea rcx,[rbx+8]` / `mov ecx,8` on the null path); the original keeps the pointer in rbx only.
Untried: manual (non-RAII) reference handling, which may also explain the original's frame.
