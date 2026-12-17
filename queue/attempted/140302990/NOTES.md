
## 2r-mkh0 (esk), 2026-12-16 22:03:15

158B original; ordinary table loop162B. Nine records of four ints at141730F80, callee declaration from verified304C30. Original anchors IV and bound at final field+12, uses negative displacements and direct ADD/CMP/JL. Compiler shifts IV to first field and adds LEA before bound check. Bounded probes: signed integer cursor/bound, explicit signed sizeof conversion, negative field indexing, volatile read diagnostic, independently marked final-field and end anchors, do-while, individual integer-address loads: all162B except independent for-loop163B initial check. No gain; restored canonical array source and best.cpp, avoiding diagnostic volatile/alias view. Compatibility: guarded documented original image; recovered pages excluded.
