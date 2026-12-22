
## 2r-lym7 (claude), 2026-12-13 00:14:22

# 0x1402CDFE0
Forwarder to sub_1402CDA70 that inserts the constant 1 as the 8th argument. Our body matches, but the original reserves a 0x68 frame where a 10-argument call needs 0x58 (16 bytes of unused locals). Tried an 11-argument callee, local structs and arrays holding the forwarded arguments; the frame stays 0x58.

## 2r-5fe7 (claude), 2026-12-22 11:56:25Z

# 0x1402CDFE0

EQUAL with one proposed entry in build/ltcg_dropped_args.json: 0x00000001402CDA70, argument 10 (counted from 0, [rsp+0x50]).
Evidence: all 13 call sites store arguments 5 to 10 and none stores the eleventh; the frames keep its slot (0x68 in the three plain forwarders, where ten arguments need 0x58); the callee reads the first ten and never the eleventh; no tail calls.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
struct Game;
struct Unit;
void sub_00000001402CDA70(Game*, Unit*, int, unsigned int, void*, int, int, int, int, int, int); // 0x00000001402CDA70

// 0x00000001402CDFE0
void sub_00000001402CDFE0(Game* game, Unit* unit, int type, unsigned int frame, void* pParam, int param, int extra, int flags, int last)
{
    sub_00000001402CDA70(game, unit, type, frame, pParam, param, extra, 1, flags, last, 1);
}
```
