
## 2r-lanes0709-esk (esk), 2026-12-17 06:44:10

Three scratch probes. Initial249 vs240 had buffer RBX, byte versionEDI/handleRDI and extra written-output slot. Explicit snapshot handle from separate addressable storage, then reuse storage lowDWORD for WriteFile result, correctly restores frame360/cookie350/path40 (780-byte path). Now242 vs240 solely two byte-version MOVZX from DIL vs native BL require REX; buffer and handle NV roles swappedRBX/RDI vsnativeRDI/RBX. Value context aggregate grouping byte version/buffer is inert and labelled non-original. Formatting and real WriteFile/GetLastError/CloseHandle import identities correct. Initial explicit hidden-file-return model remains labelled. No new padding/frame tuning.
