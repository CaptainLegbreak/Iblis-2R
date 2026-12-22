# 0x140215E60 item description: quantity line (339 B)

EQUAL. Quantity (stat 70) read through an inline helper that loads `stats` once into a local; the format string from 0x1404C3C50 goes into a named local before the sprintf call (else rdx is set first).
