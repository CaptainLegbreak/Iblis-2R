
## 2r-7a4c (claude), 2026-12-13 07:20:21

# Notes

Hash-bucket chain lookup over 16-byte {id, kind} entries, returning the index or -1. The original is a
frameless leaf that reloads the key's id and kind from memory on every iteration. Our compiler hoists the
loop-invariant key id into rbx, which forces a save of rbx and a frame (99-111 bytes vs 93). Tried
do/while, for with a reference to the entry, an early return before the loop and operand order.
