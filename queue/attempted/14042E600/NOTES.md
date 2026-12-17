
## 2r-lanes0709-esk (esk), 2026-12-17 08:10:40

Four probes258/259/258/258 vsnative255. Entire initial prefix through64-bitseed publication and subsequentdamage doubling/tail is same source shape. Native unsignedmod100 remains32-bit IMUL EAX,EDX,100/SUBR8D,EAX before low-byte thresholdcompare. Source direct byte compare lets compiler narrow intermediate: MOVZX EAX,DL;IMUL ECX,EAX,100;SUBR8B,CL (+3B). Widened final compare259 usesDWORD threshold and differs. Actual verified4AE670 Random/Limited inline shape inert258; labelled little-endian1Bmemcmp boundary alsoinert258. Restored initial258best (ordinary recurrence). No target body byte rewrite or guessed flags. Damage offsets18/20/2c/30/34/38/144 observed.
