
## 2r-lanes0709-esk (esk), 2026-12-17 06:35:33

Four scratch probes, packet48/unit queue layout exact. Initial172/native174 differs only null-sentinel materialization: native MOV EAX,-1 vs LEA EAX,[RDI-1], shifts all subsequent2B. Pointer memcmp null boundary inert172. Separate type ternary then id getter174 but19branch/register bytes differ. Default id=-1 before null branch174 but hoists MOV into zero-fill prefix,29diff. No fabricated operations or padding. Native null unit path still dereferences unit later: preserve retail behavior, not an added safety guard. Initial negative-null shape is structurally strongest except sentinel fold.
