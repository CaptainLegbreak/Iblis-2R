
## 2r-whbo (claude), 2026-12-12 06:25:13

`return callee(...) == 0` with registers passed through, but the frame is 0x38, not 0x28, with nothing stored in the
extra 0x10. A 4-arg forwarder gives 0x28; a 6-arg forwarder copies the stack args. Maybe a dead local or an
inlined wrapper that kept its frame. Sibling 0x140BABFD0 (frame 0x28) matched with the 4-arg form.

## 2r-5fe7 (claude), 2026-12-22 11:59:49Z

# 0x140B273D0

EQUAL with one proposed entry in build/ltcg_dropped_args.json: 0x0000000140BE0240, argument 4 (counted from 0, [rsp+0x20]).
Evidence: its one call site (0x140B273D0, a forwarder) keeps the slot in a 0x38 frame and stores nothing; the callee never touches it.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
int sub_0000000140BE0240(void* pA, void* pB, void* pC, void* pD, int nDropped);   // 0x0000000140BE0240

// 0x0000000140B273D0
int sub_0000000140B273D0(void* pA, void* pB, void* pC, void* pD)
{
    return sub_0000000140BE0240(pA, pB, pC, pD, 1) == 0;
}
```
