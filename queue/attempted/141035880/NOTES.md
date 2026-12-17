
## 2r-mkh0 (esk), 2026-12-16 22:53:36

160/158B strided index gather from nullable context table, records504B with unaligned pointer10C. Natural view142B; aligned union copy class130B; const-reference return expression forces actual scalar-build/SIMD-copy165B; exposing scalar count alongside copied view160B and reproduces original retained R9 count. Remaining original clears pointer/count before nullable guard, ours clearscount first and assigns zero pointer on null branch; MOVAPS source load vs ourMOVDQA, source field-read order. Top-level guarded pointer/count initialization and float/int intrinsic copy collapse stack snapshot142B. Six source probes, strongest160B labelled inferred view retained. No flag/tool changes. Guarded documented original image; recovered pages excluded.
