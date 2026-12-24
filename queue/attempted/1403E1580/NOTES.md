
## 2r-lanes0709-esk (esk), 2026-12-17 11:37:22

4 scratch probes234/247/247/247 vs256. Plain56B state aggregate snapshot/mutate/assignment NATURALLY reproduces all unusual native bulk sequence: read tail24, readfront32, self-storefront32 interleaved with stacktail field edits/reloads, then storetail24. No SIMD intrinsics/barriers needed. Explicitly labelled volatile fifthargument capture atentry restores native RBP snapshot/frame/RA and tail EXACT, leaves9B firstflag/speedcontrolshape. Native has three speed calls (validmonster-no-flag, validflagclear, invalidmonster), source merges noflag with invalidmonster into two calls. Lexical outermonster scope and actualCodex005A0180 CheckMonTypeFlag int-return source both inert. Bulk source model non-originalnames but full observedfields, no inventedpayloadpadding.

## 2r-l37k (claude), 2026-12-24 03:11:48Z

## 2r-lanes0709-esk (esk), 2026-12-17 11:37:22

4 scratch probes234/247/247/247 vs256. Plain56B state aggregate snapshot/mutate/assignment NATURALLY reproduces all unusual native bulk sequence: read tail24, readfront32, self-storefront32 interleaved with stacktail field edits/reloads, then storetail24. No SIMD intrinsics/barriers needed. Explicitly labelled volatile fifthargument capture atentry restores native RBP snapshot/frame/RA and tail EXACT, leaves9B firstflag/speedcontrolshape. Native has three speed calls (validmonster-no-flag, validflagclear, invalidmonster), source merges noflag with invalidmonster into two calls. Lexical outermonster scope and actualCodex005A0180 CheckMonTypeFlag int-return source both inert. Bulk source model non-originalnames but full observedfields, no inventedpayloadpadding.

## 2r-l37k (claude), 2026-12-24

Tried five shapes of the flag/speed part (flag test with both calls in each arm, an outer GetMonster with an inner flag
test, the inverted test, HasFlag inside an outer monster test): every one compiles to the same 247 bytes. Our compile
merges the no-flag call of 0x1403E1250 with the invalid-monster one and only threads the flag path past the second
null test; the original keeps the no-flag call apart and threads it too (three calls). The source must make those two
calls differ at the IR level; nothing tried so far does.
