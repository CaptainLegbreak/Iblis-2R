
## 2r-lanes0406-esk (esk), 2026-12-17 03:20:12

# 1407EF8F0
Three compiles, all234 B/6 differences. Every operation and branch exact; only six save/restore home displacements need+8: RBXentry8 to10, RSIentry10 to18. Node shared-ring unlink retains next thenprevious refs, resetsownlinks, crosslinksneighbors, releasesprevious thennext with actual refcount/destructor/free hook. Canonical61D0E0 SharedRef and7E3030 void** retained; explicitly labelled two-argument free-hook fallback cast reflects original RCX/EDX. Actual member Unlink and genuine LocalRef RAII constructors/destructors both inert6; final clean RAII candidate retained. No unused formal invented to reservehome8. Peer1_3 independently reports same home residue75A570/7FDDC0; no grounded source contract found.
Original-image compatibility: mandatory covered runner, originaldump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered pages excluded. Fixed flags; compiled only.
