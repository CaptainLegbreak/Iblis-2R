
## 2r-lanes0709-esk (esk), 2026-12-17 08:52:55

Three probes180/native181, allsamebody. Genuine reverse indexfor-loop over790B rows, actual sixarg3384B0 andnewlysubmitted3392D0 calls. Core loop exactly placedat+40..+9a andsameinstructions/operands incltwooffsetinduction registersRSI/RDI. Native pushesunusedR14 and homesRBX/RBP atentry18/20, savesRSI/RDI late; ours pushesRBP and late-savesunusedR14 at+50, homesRBXat20. Tailrestoresaccordingly differ. C++17 andordinaryArray::operator[] interface bothinert. No fakeformal/padding/save steering. Unknown actual3384B0 signature besides observed6ABIargs; no alias/purity claims. Nativeframe30/epilogue30 balanced (notimagecorruption). Current sourceoperator[] view is non-original minimalcontainer shape, not recovered typeidentity.
