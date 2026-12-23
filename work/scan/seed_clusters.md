# Seed clusters (open target functions, origin/main)

Family 5 blocker: anchor 1406630B0 failed to reach EQUAL in 10 attempts (best 427/441 bytes, 119/121 instructions; stack temp and loop/arg-order codegen differences remained).
Family 6 blocker: anchor 140FE39E0 failed to reach EQUAL in 10 attempts (best 776/765 bytes, 221/210 instructions; callee-saved register allocation, stack frame layout and flag/loop codegen differences remained).
Family 7 blocker: anchor 140EEF2E0 failed to reach EQUAL in 10 attempts (best 373/404 bytes; home-slot save and inlined vectorized fill/loop shape differences remained).
Family 8 blocker: anchor 14034ABF0 failed to reach EQUAL in 10 attempts (best 439/418 bytes; callee-saved register and stack-slot order plus flag-update codegen differences remained).

Method: pool = origin/main `build/functions.json` functions whose state is not
`middleware`/`protected`/`missing` and whose VA is in no origin/main queue set
(`matched`, `attempted`, `submitted`, `claimed`, `untried`, `equivalent`):
7,364 functions (7,343 unattributed, 19 stub, 2 named_unfiled).
Grouped by shared callees (generic helpers/allocators/cookies filtered out),
shared string constants, shared record offsets and similar size. No member of
these families has a matched anchor (`build/families.json` has no entry for
them). Sorted by member count, then by the simplicity of the smallest member.
"Seed" = smallest member (bytes, calls, conditional branches).

| # | family (best guess) | n | sizes | seed (size, calls, branches) |
|---|---|---|---|---|
| 1 | SIMD vector/matrix batch routines | 13 | 1101-2000 | 14105DBE0 (1101, 5, 10) |
| 2 | Vectorized conversion/update, 925-byte near-identical family | 12 | 925-948 | 140FE7870 (925, 10, 14) |
| 3 | Large struct update, 1480-byte near-identical family | 9 | 1480-1573 | 140945400 (1480, 9, 18) |
| 4 | Charset/locale table init (named language list) | 6 | 844-860 | 140324790 (844, 16, 9) |
| 5 | Fixed-capacity ring buffer ops (18 x 0x2e8 record) | 6 | 441-534 | 1406630B0 (441, 3, 13) |
| 6 | Vectorized struct update variant B | 6 | 765-999 | 140FE39E0 (765, 10, 13) |
| 7 | Strided record/index accessors (tail-call helper) | 5 | 404-566 | 140EEF2E0 (404, 0, 15) |
| 8 | Structured record decode/validation | 5 | 418-552 | 14034ABF0 (418, 11, 9) |
| 9 | Segmented span/buffer read (segment boundary check) | 5 | 455-541 | 140B64BB0 (455, 4, 7) |
| 10 | Asset dependency parser (tag-3 object callbacks) | 4 | 549-582 | 1405BEB60 (549, 13, 12) |

## 1. SIMD vector/matrix batch routines (13 members)
Members: 14105DBE0 (1101), 14105D770 (1124), 14105D2A0 (1220), 14105CDB0 (1256),
14106D920 (1528), 14106DF20 (1564), 14105B990 (1606), 141070F10 (1726),
14105C6D0 (1757), 14105BFE0 (1770), 1410715D0 (1811), 14106C9A0 (1962),
14106D150 (2000).
Shared callees: sub_140F16C70, sub_141079AD0, sub_14107A750, __security_check_cookie.
Shared offsets: +3, +4, +8, +16, +32, +88. All have 5 calls and 10-13 branches.
Best seed: 14105DBE0.

## 2. Vectorized conversion/update, 925-byte near-identical family (12 members)
Members: 140FE7870, 140FE7FF0, 140FE8780, 140FE8F00, 140FE9680, 140FE9E00 (925);
140FE7C20, 140FE8B30, 140FE92B0, 140FE9A30, 140FEA1B0 (944); 140FE83A0 (948).
Shared callees: sub_140805AE0, sub_140F08780, sub_140FEC100.
Shared offsets: 8, 12, 24, 32, 40, 56; 10 calls, 14 branches each.
Best seed: 140FE7870.

## 3. Large struct update, 1480-byte near-identical family (9 members)
Members: 140945400 (1480), 140946410 (1480), 140947610 (1480),
140948C10 (1541), 140949850 (1541), 14094A490 (1541),
140949220 (1573), 140949E60 (1573), 14094AAA0 (1573).
Shared callees: sub_1407E47E0, sub_14093F9D0, sub_1409445F0,
sub_140EDAC10, sub_140EDAD80, sub_140EDAF10, __security_check_cookie.
Three offset variants (+704/+416 shifts). 9 calls, 18-22 branches.
Best seed: 140945400.

## 4. Charset/locale table init (named language list) (6 members)
Members: 140324790 (844), 140324AE0 (844), 1403240D0 (860), 140324430 (860),
140324E30 (860), 140325190 (860).
Strings: 'Cyrillic', 'Japanese', 'Korean', 'Latin', 'Thai'.
Shared callees: sub_1402A3A60, sub_140326280, sub_140327030, sub_140BB4BD0,
__security_check_cookie, atexit, _Init_thread_header, _Init_thread_footer, memcpy.
Shared offsets: 8, 12, 16, 24, 32, 40; 16 calls, 9 branches.
Best seed: 140324790.

## 5. Fixed-capacity ring buffer ops (18 x 0x2e8 record) (6 members)
Members: 1406630B0 (441), 140663640 (441), 140662B10 (459), 140663430 (514),
140662EA0 (528), 1406628F0 (534).
Shared callees: sub_1406587F0 (record destructor), sub_14065DEA0 (constructor),
sub_14065E150 (copy). 3 calls, 11-13 branches; capacity 0x12, record size 0x2e8.
Best seed: 1406630B0.

## 6. Vectorized struct update variant B (6 members)
Members: 140FE39E0 (765), 140FE44D0 (780), 140FE6870 (980), 140FE7070 (980),
140FE6C60 (999), 140FE7460 (999).
Shared callees: sub_140805AE0, sub_140FEC100 (+ sub_1400C7050 and cookie on the
980/999 members). Offsets 8, 12, 24, 32, 40, 56; 9-13 calls, 13-14 branches.
Best seed: 140FE39E0.

## 7. Strided record/index accessors (tail-call helper) (5 members)
Members: 140EEF2E0 (404), 140EEF8D0 (425), 140EEF6C0 (514), 140EEF0D0 (526),
140EEF480 (566).
Shared callee: sub_140805FC0 (tail call). No direct call count, 9-16 branches.
Shared offsets: 2, 8, 12, 16, 24, 28, 32, 44.
Best seed: 140EEF2E0.

## 8. Structured record decode/validation (5 members)
Members: 14034ABF0 (418), 140341D90 (443), 1403443E0 (455), 14034B0F0 (539),
1403441B0 (552).
Shared callees: sub_1402AA2B0, sub_140321300, sub_140377260, sub_1403923A0,
FOG_DisplayHalt, FOG_GetReturnAddress, __security_check_cookie, exit.
Offsets include +1, +6, +8, +296, +344; 11-13 calls, 9-16 branches.
Best seed: 14034ABF0.

## 9. Segmented span/buffer read (segment boundary check) (5 members)
Members: 140B64BB0 (455), 140B64790 (511), 140B64360 (521), 140B64990 (539),
140B64570 (541).
Strings: 'casc', 'requested span is outside segment boundaries'.
Shared callees: sub_140B6A0B0, sub_140BD1C10, plus one variant helper per member
(sub_140B613F0 / sub_140B61080 / sub_140B650A0 / sub_140B60DD0 / sub_140B61B10 /
sub_140B640A0). Shared offsets: 656, 664, 672, 680, 688 (+4, +8, +32/48).
4-6 calls, 7-11 branches.
Best seed: 140B64BB0.

## 10. Asset dependency parser (tag-3 object callbacks) (4 members)
Members: 1405BEB60 (549), 1405F75D0 (549), 1405F7010 (554), 1405BE8B0 (582).
String: 'dependencies'.
Shared callees: sub_140069180, sub_140069EC0, sub_14006A120, sub_14006BE20,
sub_1406E4C00, sub_1407C8A30, __security_check_cookie.
Shared offsets: 8, 12, 16, 24, 30, 112, 296; 13-15 calls, 11-12 branches.
Best seed: 1405BEB60.

## Chosen seed
Seed: 140B64BB0 from family 9 (segmented span/buffer read). It has the fewest
branches (7) among the top-family seeds and is a small container/range accessor.

Round 23 Family 10 anchor 1405BEB60: 8 attempts, all DIFF (size 454/555/542/552/555/542/555/555 vs 549); target has chained unwind regions and six saved registers, per-unit build does not produce that shape. Blocker logged in work/1405BEB60/NOTES.md; members not adapted.
