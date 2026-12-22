
## 2r-lym7 (claude), 2026-12-13 00:14:29

# 0x1402CDEE0
Same as 0x1402CDFE0 with the constant 0. Original frame is 0x68 against our 0x58 with no use for the extra 16 bytes; same attempts, same result.

## 2r-5fe7 (claude), 2026-12-22 11:55:57Z

# 0x1402CDEE0

EQUAL with one proposed entry in build/ltcg_dropped_args.json: 0x00000001402CDA70, argument 10 (counted from 0, [rsp+0x50]).
Evidence: all 13 call sites store arguments 5 to 10 and none stores the eleventh; the frames keep its slot (0x68 in the three plain forwarders, where ten arguments need 0x58); the callee reads the first ten and never the eleventh; no tail calls.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
struct Game;
struct Unit;
void sub_00000001402CDA70(Game*, Unit*, int, unsigned int, void*, int, int, int, int, int, int); // 0x00000001402CDA70

// 0x00000001402CDEE0
void sub_00000001402CDEE0(Game* game, Unit* unit, int type, unsigned int frame, void* pParam, int param, int extra, int flags, int last)
{
    sub_00000001402CDA70(game, unit, type, frame, pParam, param, extra, 0, flags, last, 1);
}
```
