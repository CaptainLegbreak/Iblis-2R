
## 2r-mkh0 (esk), 2026-12-16 20:58:37

Buffer read from24B registry entries keyed by Handle->record. Original loads count before data, key before empty check, compares memory to key then reloads matched record. Ordinary loop/helper sources157B but data load comes before count (relocation mismatch), key delayed after empty check and record reused. Explicit cached range/key and FindRecord helper unchanged. Labelled volatile count/handle/entry diagnostics160B and change key/register allocation; not adopted. Need real registry/lookup source types/context; canonical globals are known but pointee fields not yet established. Compiler launches5. Guarded documented original image; recovered pages excluded.
