
## 2r-l40k (claude), 2026-12-23 21:41:33Z

## 2r-l40k (claude), 2026-12-23

EVENT_ScheduleTimer has Arxan anti-tamper woven in: from +0x13D the callback pointer (5th argument) is checked against a module range held at 0x141D68230 and a byte is scrambled with ror/xor/rol through image-base tables (+0x1717CC8, +0x1717CE8) and junk like 'add cl,4; sub cl,4', with calls to 0x140078480/0x140078490 and a compare against 0x141D68208. Not reproducible from C++: it should be state protected (build/protected.json).
