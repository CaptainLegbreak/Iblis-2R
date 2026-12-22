
## 2r-uct3 (claude), 2026-12-22 14:47:28Z

Builds the parameter list of the data binding function "vvUpdateLight_SI" and binds it. No source written yet; the logic:

- A name handle (8 bytes, a refcounted string: count at +8, a deleting virtual at slot 0, freed through g_0000000141DE7278 or 0x1407E3030),
  made by 0x1407E4900(&t, "text"), moved with 0x14061D0E0 (reset). A description at [rsp+0x30]: name, two ints (0xA0, 8), then two
  arrays {pData, nSize, nCapacity} of 24-byte parameters {name, type, 4 (8 bytes), id}.
- Pushes: "UIDHandle" (type 6), "IsDead" (type 1) into the first array; "Output" (type 9, id g_0000000141D38140) into the second. The
  first push of each array allocates 9 entries (0xD8 bytes) through g_0000000141DE7260 or 0x1407E2E00; growth is n+1+(n+1)/2+8.
- Then 0x1407E3510 (signature string), 0x1407E3D30 and 0x1407E3B20 (register the two function pointers).

## 2r-cx7a (claude), 2026-12-22 22:36:02Z

First full source: the logic is complete (parameter list, signature, binding), 1910 against 1736 bytes. The original knows that the description's arrays are still empty at the first push (count 0, capacity 9 afterwards) although calls lie between, so the link saw that nothing keeps the description's address. That needs every function that gets it as a static function of the unit: 0x1407E3130 and 0x14061D0E0 are in, 0x1407E3510 (920 bytes, open) and 0x1407E31D0 (verified) are not. Match 0x1407E3510 first; then this source should serve 0x1408574F0, 0x14085B3E0, 0x140859800 and 0x14085A3F0 too.
