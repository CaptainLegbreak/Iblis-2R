
## 2r-mkh0 (esk), 2026-12-17 08:08:46

Guarded documented original image; recovered pages excluded. Two source probes. All operational bytes exact; five remaining bytes are frame size and corresponding home displacements: source30h vs native40h, savedRSI/RBX homes40/48 vs native50/58. Actual emitted descriptor fields cover16 bytes atstack20 (kind0,subtype1,count4,payload8), callback four visible register args, canonical allocatorFree paths all exact. Labelled local alignas16 was inert and removed. No proven descriptor extent beyond16 or extra outgoing args; do not invent padding/unusedformal to reserve16. Native full callback descriptor contract may establish missing frame space. Baseline restored.
