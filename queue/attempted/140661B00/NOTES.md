
## 2r-7a4c (claude), 2026-12-13 07:04:02

# 0x140661B00

Builds begin {ring, head} and end {ring, (head+20)%19} and calls 0x140662210(ring, &out, &begin, &end). The original builds end in the [rsp+20h] temp, copies it to [rsp+30h] with movaps/movdqa, then rebuilds begin in the same temp. Our build constructs both in place (76 B vs 91 B).
