
## 2r-l38k (claude), 2026-12-30 05:38:14Z

2r-l38k, 2026-12-30. Everything is known but the stack order: the original has the 120-byte command lowest (rsp+20h), then the 20-byte clip command and one
rectangle temporary in the same slot (rsp+A0h), then the clip rectangle (rsp+B8h, shared with the first branch's temporary); ours has the big one last. It also
fills the command in another order: 3 at +54h, the flag, 16 zero bytes at +68h, 12 at +5Ch, then the first color, the type, the rectangle, the other colors. The first
argument of 0x14057BDC0 isn't read there (build/ltcg_proved_args.json). No effect: the verified body of 0x14057BDC0 in the unit, an else branch or a return.
