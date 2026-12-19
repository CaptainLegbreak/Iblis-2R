
## 2r-mkh0 (esk), 2026-12-19 06:46:50

First source-led attempt for ordinary ActInfo140 row-vector move assignment. Source role independently established by complete loader parent (ActInfo23F9E0 exact or fullsource-positive Levels29E040); only direct allocator dependency. Actual row field layout and extent are copied from the parent's full schema/postpass rather than an arbitrary byte count. The complete generic move/borrowed-copy logic is supported by the93847 row-vector templates and other known container specializations. Trivial destination lifetime begins before ordinary POD assignment, preserving actual values.

Two valid scratch bodies only: natural explicit ownership-mask view gives377/native378, colors selfRDI/maskRBP/endR14 versus native selfRSI/maskR14/endRDI; one-byte length difference is register/save encoding. Actual63-bit capacity/not-owned bitfield type view gives379/native378; no gain. Initial source restored; both full source variants retained privately. This is an honest register-allocation/source-type negative, no EQUAL claim, no repeated grammar search. No flags/qualifiers/barriers/fake uses or padding. Header-light standard placement new avoids current missing crtdbg.h; all compilation remains in stock match.py with pinned flags.

Exact official pinned image, no compatibility runner. Source/tries/notes archived outside Git; no bytes/objects/disassembly committed.
