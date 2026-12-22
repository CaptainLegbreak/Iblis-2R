
## 2r-5d28 (claude), 2026-12-22 03:58:05Z

# 1407F48B0 float reader

best.cpp is 676 bytes against 672. Same control flow and calls; the rest is code shape:
- Digit tests: retail loads 0x80 into ax and ANDs the table word into it; ours loads the word and ANDs.
- Integer digit loop: retail does movsx/inc/sub before the mulsd and adds into xmm6 in place; ours adds into xmm0 then copies back.
- Exponent sign: retail tests '-' and '+' with two compares; ours folds them into one (lea -0x2b / test 0xfd). Splitting into if/else if makes it larger (692).
- Exponent digits: retail forms e*10-48+d as ((e*5)-24)*2+d and negates the result with neg/cmovne; ours keeps e*10+d and subtracts from 0x30.
- Tail: one extra jmp and cvtpd2ps.
Tried: different forms of the digit expressions (no change), split sign test (worse), separate *= / += (no change).
