
## 2r-lanes0709-esk (esk), 2026-12-18 19:05:16

Whole primary MissMode.cpp1293/005A9FB0 + D2MOO, anchored supported srvhit7 table; all current gameplay dependencies established. Retail extensions corroborated: hitPar2 return modes, combined demon/undead filter3, hitPar11 fallback. No protected/network body work.

Six bounded scratch probes. Initial raw938/native942 is NOT a four-byte operand near hit: target RSI vs native RDI, zero RDI vs native RSI, collapsed bool return tails and other differences. Explicit branch returns recover target RDI / zero RSI and native return branches, raw927 / normalized920 / native942. Native two independent undead byte tests vs compiler combined TEST 18h remain; native has null-record->common bool-result join whereas ours early-fallback. Bool bitfield representation inert; int-return helpers + reversed min publication raw931, explicit mutable undead bool publication raw971 worse; primary monster-before-player lexical order raw927 inert. All source variants retained.

Stat and actual noncrypto seed/RNG complete source bodies are actually inlined (target relocs inspected). No invented clobbers or target helper call omissions. No EQUAL claimed. Current candidate branch927 is useful structure; automated best raw938 is numeric distance only and is not operationally closer. Future fresh mechanism should address real boolean helper boundaries/flag-field expression, not broad spelling.
