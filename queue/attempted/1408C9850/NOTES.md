
## 2r-cm01 (claude), 2026-12-21 13:07:47Z

## 2r-cm01 (claude), 2026-12-21

Close-miss sweep (see work/scan/close_miss_forms.md). Tried 20 source forms to make MSVC strength-reduce pFirst relative to pOut (const/restrict params, while/for/do-while, count/index loops, local pSrc, increment placement, byte-step cast). All stay 162 B (or longer) with both pFirst and pOut as separate induction variables; original has one IV with pFirst-pOut delta. Needs a form that triggers that IV elimination under the fixed flags.
