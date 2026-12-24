# 0x140227630 item record value at 0x90, falling back to 0x80

- Asserts the item exists, is unit type 4 and has a record from 0x140214DE0.
- Returns the record's int at 0x90, or nValueA at 0x80 when that is zero (sibling of 0x1402281C0).
- Field names follow the tree: tableIndex at unit 0x1BD, nValueA at record 0x80.
