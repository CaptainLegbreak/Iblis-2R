
## 2r-lanes0709-esk (esk), 2026-12-17 11:17:48

5 scratch calls including initial duplicate member declaration compile error. Physical224B record model fields0..20 scalar,96B member28,ints88/8C,24B array90,4tailintsD0..DC. Constructor custom placement245, actual<new>241, stduninitializedcopy274, direct Assign241 vs225. Native two affine source/dest cursors at+20 plus separate returnedoutRSI; source one affine source+8 and destbase causes long positive displacement stores. Original membercopy/array calls and scalar dataflow recovered, no original record typename claimed.
