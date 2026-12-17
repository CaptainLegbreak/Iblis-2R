
## 2r-lanes0709-esk (esk), 2026-12-17 00:36:39

Packed12 packet60: kind1 data9; getter27D9A0 byte8 into2; unitId3; firstword7; secondword9; flagsbyteB. Two unit/type2 asserts. Natural source raw270/norm256 vs266. Main body correct offsets/order but source pushes RBX/RBP/RSI/RDI/frame58 while native homes RBX atincoming+18 then3push/frame50 (restored fromrsp80), shifts fifthargA0vs90. Also firstword usesRBP/sourceflagsRSI vsnativefirstRSI/flagsRBP. C++17 and explicit localunsigned flags/first snapshots inert.3compiles. No intrinsic/flags/steering. Closely related home-save convention blocks35AE10/35AA10 aswell.
