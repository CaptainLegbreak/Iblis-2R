
## 2r-6yyw (claude), 2026-12-22 12:01:57Z

# 0x140C69E00

Find-insert-position in a tree keyed by (unsigned kind, string name); kinds 3 and 4 compare by kind alone. Same shape
as the verified 0x1408F4830. The comparator must compute `a.kind < b.kind` first and only replace it with the
string compare when the kinds are equal and not 3/4 (candidate.cpp); a return-early comparator gives the wrong
branch structure. What remains is register allocation: the original holds the key's kind in ebp and saves r15
late (shrink-wrapped, loop only); ours puts the kind in r15 and saves it in the prologue. Tried hoisting the kind
into a local with a three-argument comparator.
