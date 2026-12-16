# 0x1408B4D50

EQUAL (with match.py PGO layout). Returns a 0x18-byte type info by value: its own index (a function-local static from the shared counter g_141F6C978), the type id from 0x1408B55E0 and an empty name. Read the static into a local before calling the id function; written inline in the return, the call comes first. The name is a default-constructed StringView temporary passed by value, which gives the stack temporary and the movups copy.
