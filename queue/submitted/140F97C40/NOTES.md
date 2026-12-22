# 140F97C40: shared-pointer assign loop

Right length (180), every instruction equal but this (original rsi) and the count (original rdi), which are swapped.
Tried about 3,000 variants: assign helper shapes, parameters by value, reference or struct, constructor forms, bounds, index types, a flat struct, Ref constructor forms. All keep this in rdi and the count in rsi.
