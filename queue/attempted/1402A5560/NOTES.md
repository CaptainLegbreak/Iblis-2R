
## 2r-lanes0709-esk (esk), 2026-12-17 02:26:43

Five compiles all296vs280: flat tagged-array move/deep-copy; explicit ownedflag clear afteralloc; equivalent labelled whole-word taggedcapacity assignment + trivial assignment; natural Array move-ctor/placement boundary; explicit Record memcpy copy-ctor. Body semantics recovered. Native selfRSI/endRDI/destRAX and copytailECX; source selfRDI/endRSI/destRDX and copytailEAX, changing loop placement by16B. Tag field writes are faithful; no padding/synthetic saves. Current ordinary ctor model preserved; flat-model.cpp records earlier variant.
