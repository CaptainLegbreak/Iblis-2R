
## 2r-mkh0 (esk), 2026-12-16 19:21:14

Compatibility: documented original image via guarded runner;105 recovered pages excluded.

Best155B/87diff. For each8-byte offset record, generates one output row of source-width32-bit values plus record offset; outputend is32-bit product of width*rows. std::generate_n with captured source and byteindex reproduces155B scalar loop. Original has RBP outputend, RSI width, RDI owner, RBX offsetcursor, R14 bytewidth and an unused R15 save/restore; ours uses R14 end, RSI width, RDI owner, RBX offsetcursor andRBP bytewidth, omits unusedR15save and has different conditional setup, balanced by padding. Inner operations match conceptually, original bytecounter +=4.8 compiles: direct32-indexvectorized339B; volatile count-downbyteoffset174B affinefusion;64-indexloop105B; stdgenerate_n155B90diff; capture-byvalue/size155B87diff; bytecounter155B87diff; removingvolatile unchanged155B87diff (retained no qualifier); stdgenerate range112B. Need actual generator/iterator helper type or original library optimization context; don't repeat equivalent basic loops. No unused-register forcing introduced.
