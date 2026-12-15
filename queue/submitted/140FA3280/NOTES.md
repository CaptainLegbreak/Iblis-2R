# 0x140FA3280

EQUAL with match.py's PGO layout. Constructor in the family of 0x140F79ED0: the type id is a thread-safe static taken from the shared counter g_141EBB248 with _InterlockedExchangeAdd. The stores come in the order +0x08, +0x0C, +0x10 (type id), vtable, then +0x18..+0x38: all three dwords must be volatile, or the compiler moves the type id and vtable stores first (two volatile) or merges +0x08/+0x0C into one qword store (none).
