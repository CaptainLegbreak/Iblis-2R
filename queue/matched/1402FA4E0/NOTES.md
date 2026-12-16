# 0x1402FA4E0

Asserts the record and its entry at +0x20, leaves them alone when the entry's mode byte (+0x5C) is 0x62 or already the wanted mode (0x72 for action 11, otherwise 0x6C), and otherwise replaces the entry with 0x1402A1A60(type, entry id at +0x2C, wanted mode). Two plain D2_ASSERTs; the type is the first argument as an unsigned char (the early movzx r9d,cl).
