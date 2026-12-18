
## 2r-lanes0406-esk (esk), 2026-12-17 22:00:57

Stock official tools, exact pinned reference67053568747a927b8e3faa43eecbe535965e6ff4a7d74f243a0278c34f25d377, official setup passed. No legacy runner/overrides.

One fresh source-led compile. Actual verified Codex StatsEx.cpp00624ED0 STATLIST_GetBaseStat body fully read and agrees with lookup/minimum/unit-type behavior; medium93847 caller hint misleadingly names UnitBaseStat, so not adopted. New mechanism: full newly verified250C10 body static/noinline, independently113B EQUAL in same receipt. Caller remains110/native109, confirming real helper knowledge does not resolve prior mode two-memory-CMP vs range/CSE issue. All prior notes read, no repeated mode grammar/volatile tests. Current full source preserved.
Source SHA256 dd46fa4db72edaeecfcb567ea4415a0b3832a3e71a999f2b755eb533e41c8502
