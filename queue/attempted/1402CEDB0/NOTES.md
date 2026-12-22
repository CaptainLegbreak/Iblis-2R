
## 2r-pty9 (claude), 2026-12-13 00:37:16

Wrapper: forwards (p1..p5) to 0x1402CDA70 with constant 0x7F and 0 slotted in, plus the 7th to 9th args, and returns its own 6th argument. Our source gives the same instructions but a 0x58 frame; the original reserves 0x68, so 16 extra bytes of stack are reserved that nothing writes. Perhaps the callee takes a 16-byte struct or more stack args in the original, or there is a dead local.

## 2r-5fe7 (claude), 2026-12-22 11:57:02Z

# 0x1402CEDB0

EQUAL with one proposed entry in build/ltcg_dropped_args.json: 0x00000001402CDA70, argument 10 (counted from 0, [rsp+0x50]).
Evidence: all 13 call sites store arguments 5 to 10 and none stores the eleventh; the frames keep its slot (0x68 in the three plain forwarders, where ten arguments need 0x58); the callee reads the first ten and never the eleventh; no tail calls.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
struct Game;
struct Unit;
void sub_00000001402CDA70(Game*, Unit*, int, unsigned int, void*, int, int, int, int, int, int); // 0x00000001402CDA70

// 0x00000001402CEDB0
int sub_00000001402CEDB0(Game* game, Unit* unit, int type, unsigned int frame, void* pParam, int param, int extra, int flags, int last)
{
    sub_00000001402CDA70(game, unit, type, frame, pParam, 0x7F, extra, 0, flags, last, 1);
    return param;
}
```
