
## 2r-uct3 (claude), 2026-12-12 23:12:59

Packed message {+1 kind byte, +2 mode byte, +3 unit id, +7 value word, +9 flag byte}: look the unit up, then call the setter with the value (read into a local `int` before the lookup), flag and mode. The candidate matches every instruction except the frame: the original reserves `sub rsp,0x30` and ours `sub rsp,0x20` (3 bytes: the sub and the two rbx home offsets). Tried a local block, a struct returned from the lookup, and a temporary array for the last two arguments; none widens the frame. The extra 16 bytes are probably a temporary that LTCG removed after the frame was laid out.
