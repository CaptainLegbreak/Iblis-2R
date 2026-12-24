
## 2r-l38k (claude), 2026-12-24 02:42:12Z

# 0x140278A70 unit condition text parser (pairs with 0x1402790E0), 1380 B, D2R only

(version, kind 0..8, text, int* valid) -> value or -1. Kind 0 unit type names (player 0 .. roomtile 5);
1 tail call 0x1402788A0(version, text, valid); 2 and 7 -1; 3 monster flags (unique 8, champion 4, super 2,
minion 0x10, herald 0x200, heraldminion 0x400); 4 item code (text up to 4 chars padded with spaces, looked up
with 0x140761FF0 in the table at data tables +0x1360); 5 item quality names (unique 7, set 5, rare 6, magic 4,
crafted 8, lowquality 1, normal 2, hiquality 3, tempered 9); 6 difficulty (normal, nightmare, hell);
8 0x1407622C0(data tables +0x1460, text) when that table exists. Every kind but 1, 2, 7 sets *valid = 1 first.
0x1414E6E40 is the case-insensitive compare.

candidate.cpp is 1340 bytes against 1380. Writing each kind as its own inline parser called as
`*valid = 1; return Parse(text);` gives the image's per-branch returns (one inline chain merges the returns
across kinds and is 1088 bytes). Left: MSVC keeps -1 in rsi for the whole function, where the image builds
`mov reg,-1` inside each kind; __forceinline, defining the parsers after the caller and a default label do not
change that.
