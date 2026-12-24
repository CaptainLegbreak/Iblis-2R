
## 2r-l38k (claude), 2026-12-24 08:31:37Z

4 bytes left with a local table entry for argument 2 of 0x140B66AD0 (none of its 7 call sites sets r8, the body writes r8 before reading it at +0xDB): the span's offset sits in r8, the image has rax.
Passing 0 gives rax but the wrong order of `lea rdx` and `mov byte [rsp+20h]`. No entry asked for yet, because no source is byte-equal with it.
What settled the rest: 0x140BC60B0's verified body in the unit (`lea ebx, [r9-0Bh]`), and a log line that a constant level turns off after the second key text, which keeps its buffer apart (frame 0xD0, not 0xA0).
