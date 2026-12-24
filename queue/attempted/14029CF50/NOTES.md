
## 2r-5d28 (claude), 2026-12-20 00:03:35

# 14029CF50

Fraction (clamped 0..1) of one kind of collection the player has, by kind byte: each kind walks a global
array, looks each key up in one of three hash maps in the first argument (buckets at +0x08/+0x28/+0x48, bucket
count at +0x00/+0x20/+0x40, fmix64 hash of a 32-bit key), counts hits and divides by a global total.

Cases 1 and 2 are plain (best.cpp has them). Case 0 is the hard part: its array has 16-byte entries that are a
variant (8-byte storage, 64-bit index at +8). Each entry is copied into a local variant (index set to -1, then a
copy function picked from a two-entry function-pointer table built on the stack, called with
[rsp+0x88], [rsp+0x20], the entry), and the key is read only when the copy's index isn't 1. Reproducing that
needs the game's own variant type (copy constructor through a per-alternative table, 64-bit index), which no
matched unit has yet; best.cpp reads the entry directly, so it is 813 vs 938 bytes.
