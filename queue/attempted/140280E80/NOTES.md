
## 2r-lanes0709-esk (esk), 2026-12-16 22:26:23

Faithful direction setter baseline raw190 vs retail172. All hot-body operations match, including packed fixedpoint target and low-byte direction->float conversion. Two retail assertion message setup LEAs contribute14 removable bytes; their first long JE needs6->2 contraction after deleting those. Guarded matcher currently reports raw190 and applies neither normalization here. No artificial source/ABI change adopted. Direction helper verified wraps output to0..63, so byte conversion is semantically justified.
