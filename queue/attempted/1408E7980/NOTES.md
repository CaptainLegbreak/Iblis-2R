
## 2r-lanes0406-esk (esk), 2026-12-17 03:08:17

# 1408E7980
Five compiles, best212/233 B. Source transferred from own exact4CB8E0 actual string move/copy, changed inline/resetcapacity16. Native initialization reads old capacity word, masks800000000000000F, OR15, then ORhigh; our compiler coalesces initial capacity15/notOwned1 to constant800...F (loses about21 B) and later inline branch retains redundant metadata mask. Remaining copy and owned-steal layout fits. Volatile capacity field269B worse and discarded. Data terminator between cap/ownership statements213B; true inherited base constructor212B. No padding introduced. Need actual construction/bitfield phase; single-word constant folding is current blocker. Original native leaves moved-from data/size untouched.
Original-image compatibility: mandatory covered runner, dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered pages excluded. Standard pins, compiled only.
