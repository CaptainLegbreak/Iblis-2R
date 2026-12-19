# 0x1402859A0

Walks the owner's entry list (0x68, next at 0x10); for each active entry in state 1 with a unit id, finds the player unit, checks its player data's 0x01020304 signature and follows the chain of linked records, returning 1 when any record has its flag byte at 0x9C set.

- The record pointer must be read twice from the link (once for the flag test, once after the type test); read once into a local, MSVC drops the later null test because of the earlier dereference.
