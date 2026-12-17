
## 2r-lanes0406-esk (esk), 2026-12-17 08:04:46

Best250/native256. Correct owned free/steal/reset path but empty inline-word store moves before header stores. Borrowed alias-safe assignment count/first/index use R14/RSI/RBX versus native RBX/RBP/RSI and branch structure differs. Splitting actual memcpy calls, pointer-based zero store, Assign helper and flat header view inert. Real reserve A2CEF0 declaration kept; minimal observed header+inline first word does not assert original full String extent. No invented padding/qualifiers/barriers.
Actual scratch compiles: 4. Original-image guarded runner/pinned compiler; SHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered/missing pages fail closed. No exact.
