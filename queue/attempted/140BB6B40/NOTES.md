
## 2r-mkh0 (esk), 2026-12-16 22:21:56

158B ordinary Windows mouse-mode state update; import relocation sequence differs because original clears EDX/R9D before resets and tests saved BL, ours retains DL until branch then clears argument registers. Shared Reset16 zero fixes two-XMM161B to158B; ternary int speed baseline uses CMOV, int64/pointer conditional and inline speed helper restore branch but scheduling still differs.6 probes. Imported SystemParametersInfoW inferred from SPI_SETMOUSESPEED0x71, pointer-valued integer speed, no flags; A/W cannot be uniquely distinguished from this nontext action alone, so no import naming promoted. HWND bool cliphelper canonicalBB5890. Source includes no tool changes. Guarded documented original image; recovered pages excluded.
