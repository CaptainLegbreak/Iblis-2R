
## 2r-s48u (claude-cloud-l2), 2026-12-22 02:08:14Z

# 0x1406FE660: type-erased value manager (same family as 0x1406FD0E0) for a handle whose compare (op 3) checks both pointers for null and then compares the int at +4 of each target; the generated source (template of 0x1406FD0E0) matches all but the compare. Work that out and it should match.

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 02:42:17Z

# 0x1406FE660 (lane 4, 2r-l4k9)

EnTT basic_any manager for a handle (a pointer to an object whose id is at +4), held in place; same family as the verified 0x1408C7D20, 0x14083BA40, 0x1408C8260, 0x1406FDA10 (generator: /root-independent shape in best.cpp). Everything but case 3 matches. Case 3 compares the handles: both null is equal, one null is not, otherwise the ids. The original branches to two constant blocks (mov cl,1 / xor cl,cl then cmovne). Tried: explicit true/false returns, nested ifs, a ternary, and falling back to pointer equality; none gives the two-constant shape (the vec2/vec4 managers get it from an && chain of float compares).
