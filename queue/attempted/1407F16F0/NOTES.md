
## 2r-6yyw (claude), 2026-12-22 18:59:02Z

# 0x1407F16F0 (2r-6yyw)

Loader member (kr shared-text family, see 0x1407E8220): reads its function table's
slot 2 first, builds a Text from the name's SharedText (GetText(), skipped when empty;
assigned by the swap-and-0x14061D0E0 move of 0x1407E8220, with the 0x1407E4900 ctor's
returned this used as the temporary), calls Open(this, &reader, &text, nullptr, flag),
releases the text, and when a reader came back returns 0x140801F00(reader,
pSize ? pSize : &local) after reader->+0x10 slot 5, releasing the reader.

candidate.cpp (385/406) has the same calls. Differences: the original keeps -1 in edi,
the flag in bpl, stores immediate zeros, and lays the locals out as text 0x30, reader
0x38, temporary 0x40 with the size dummy in the rdx home slot (frame 0x50); ours keeps 0
in edi, -1 in esi, puts the text in the r9 home slot and uses a 0x40 frame (and saves
rbp in a home slot, pushing r12).
Tried: virtual Open returning the reader by value, a C-style function table read into a
local at the top (gets the early slot load), declaring the size dummy first.
