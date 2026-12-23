
## 2r-cx7a (claude), 2026-12-23 23:22:47Z

1818 of 1770 bytes, structure complete (names, texts, the three CComBSTR, both log lines). What is left is stack packing: the original puts the two-reference call object (rbp-70h) into the slot that the log's text and number buffer use, and the BSTR of the first name into the slot of the second (rsp+38h), so the link knew 0x14132DC30 keeps neither address. In one unit they count as escaped. Texts bound to const references get their slots after the log's, as in the original; the program's BSTR given to a second owner after the first call puts it in rbx
