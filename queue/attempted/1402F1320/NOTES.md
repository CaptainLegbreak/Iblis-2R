
## 2r-mkh0 (esk), 2026-12-17 07:40:59

Original documented image via guarded runner; recovered pages excluded. Three bounded compiles. Corrected inherited sibling order field offset60 to observed64. Baseline167B still differs: eligibility truncates to byte MOVZX/SHR CL vs native DWORD load/SHR RCX; best/current preserved RDI versus native RSI, and Prepare materializes SETNE before nonnull branch rather than native redundant null-path TEST/SETNE/TestEAX. Explicit success return/null return folds to155B and was discarded. This is the same preparation/eligibility family saturated in sibling2F13D0; no repeated broad probes. Full actual downstream helpers remain unknown; no fake clobbers or source identity asserted.
