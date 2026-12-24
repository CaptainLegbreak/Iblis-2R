
## 2r-mkh0 (esk), 2026-12-17 04:27:26

Closest165/native164 after5 grounded forms, broader CFG than1byte-only. Four boolean helper inputs (nativeMOV R9B1, MOVZX R8D/R9B, MOVZX EDX/R9B, stackbyte1) reproduce call setup; original int/int/bool/bool was175B. Explicit type/mode/AI guards165 but folds repeatedtype1 check and places player mode block early. Shared generic Dead bool switch175; rawint helper plus invertedAI186; forced-inline if-chain bool169/int169. Need original generic dead/AI accessor boundary to reproduce native EDX type live and false-before-true common exits. Actual offsets/modes/flags/AI null behavior retained. Best165 source preserved; no extra opaque call or invented flags/use. Original guarded image; recovered pages excluded.
