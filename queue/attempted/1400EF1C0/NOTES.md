
## 2r-cl1 (claude), 2026-12-11 18:48:23

D2R rewrite: the hover text is built with engine strings (sub_140063E90 / sub_140064800 / sub_140066420 / sub_140066B50 / sub_1400648B0, freed through the allocator vtable +0x20), localized lookups (sub_140757D50, sub_14005CDB0, sub_14007A040), a type-erased callable (call rdx) and sub_140B4BB80 twice. The 1.14d body (char buffers, isspace) is not the shape; the codex_convert draft fails on isspace.
