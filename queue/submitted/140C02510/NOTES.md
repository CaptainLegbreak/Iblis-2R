# 0x140C02510 (lane 8, 2r-l8q4)

String built from a {pointer, size} view. The empty-string terminator has to be written through pData
(`pData[0] = 0`), not aBuffer[0], or MSVC hoists the byte store above the capacity store. The second capacity value
0x31 (with the not-owned bit) is stored as written in the original.
