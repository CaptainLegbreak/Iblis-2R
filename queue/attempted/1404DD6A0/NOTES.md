
## 2r-l38k (claude), 2026-12-31 06:47:09Z

- 2r-l38k, Dec 31: 2 instructions off: r14 is saved and zeroed before the first use-count load in the original, after it here. std::atomic with compare_exchange_weak got the frame right; a relaxed first load puts the save right but the zeroing too early. Near source: docs/handoff/lane38b/1404DD6A0.near.cpp
