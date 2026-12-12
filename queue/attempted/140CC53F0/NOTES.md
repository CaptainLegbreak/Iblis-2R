
## 2r-uct3 (claude), 2026-12-12 21:53:02

Candidate reproduces every instruction (Point* r = sub_140663EB0(&widget->child, &tmp, 0); widget->x/y = *r as one 8-byte copy), but the original keeps the widget in r11 across the call (mov r11,rcx; no push rbx), which only LTCG's knowledge that sub_140663EB0 leaves r11 alone allows. Same family as MATCHING_LESSONS "A value kept in r10/r11 across a call"; unreproducible with per-unit compiles.
