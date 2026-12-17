
## 2r-lanes0406-esk (esk), 2026-12-17 03:20:12

# 140F058C0
Seven compiles. Best234/233 B uses supported #pragma intrinsic(strcmp), yielding the exact native unsigned byte comparison core (EDX/ECX loads,SUB,JNE,INC,TEST;R8 delta). Initial hand comparator236 B kept extra nonvolatile temps. Explicit branch-only const-volatile flags snapshot238 B improved outer roles but inverted string cursors; adding true Data reread/index accessor262 worse. Intrinsicstrcmp234 B restores exact comparison core, but source hoists name flags before nullable-key branch and strength-reduces entries array; native flags read inside branches and index-scaled load. Volatile first flag snapshot236 B, do-while230 B restores indexed addressing but outer count/index/out roles differ; early index declaration inert230. No manufactured padding/extra formals. Native null-name/null-key equivalence preserved. Data signflag at10, inline20,entryName50; registry pointer chain40/78 and array88/count90.
Original-image compatibility: mandatory covered runner, originaldump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered pages excluded. Fixed flags; compiled only.
