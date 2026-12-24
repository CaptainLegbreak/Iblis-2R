
## 2r-l37k (claude), 2026-12-24 08:31:33Z

# 0x1404FA580 spawn a described model and fill its EnTT record: 16 bytes off (2r-l37k)

candidate.cpp: layer = !desc->hidden, the instance from 0x1407EA880 fetched in its own statement (so the description is
reloaded after it, as in the image), 0x14080BA10(instance, model source, matrix, null entity 0xFFFFF, name, layer),
the record from 0x1404FA700, then name (string operator= with the self test, 0x1400648B0), the 4x4 block, two
{x, y, n} triples, the flag, the two ids, the set flag and a weak reference assigned from the owner pair.

Left: the argument setup of 0x14080BA10: the image takes the description into rdx (later the source) and sets
r8 = matrix early; ours takes it into r8 and sets r8 last. And the two saved registers sit in other home slots, which
match.py fixes only when nothing else differs. Tried: description through a local pointer or reference, the name and/or
source into locals in both orders, a named null entity, the matrix by reference, a member call on the instance.
