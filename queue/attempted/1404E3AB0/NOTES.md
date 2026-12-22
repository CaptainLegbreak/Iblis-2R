
## 2r-m14k (claude), 2026-12-22 18:49:00Z

# 0x1404E3AB0: everything but the home slots

Reads a text from the settings file into a String (long string, then sub_000000014005D060, then a move). The body is equal; the frame
isn't: this function has a /GS cookie, and our build then keeps the home slots of all its used parameters for their copies, so rbx and
rsi are pushed or spilled in the frame (0x188) where the original saves them in the home slots (0x180). Tried: the parameters by
value, by reference, as one-member structs, const, copied to locals, and unused ones left out. A named long string gives the right
slots but compares its capacity again instead of sharing the constant test. The same body is inlined in the matched 0x140845700, and the
helpers are in contrib/families/settings/settings.inc.
