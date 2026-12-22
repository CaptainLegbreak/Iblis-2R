
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 06:18:32Z

# 0x1410C1790 (lane 4, 2r-l4k9)

best.cpp uses the verified types of 0x1410C16C0 (Ref, Size) and passes its four arguments through; the third argument is the size followed by a layer count. 72 vs 77 bytes: the game computes height*layers into eax, loads the width separately and multiplies, then scales with lea r8d,[r8*4]; ours chains the multiplies in r8d and uses shl. Tried every operand order, a separate count local (signed and unsigned), sizeof(unsigned int), << 2 and a 64-bit product.
