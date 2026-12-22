
## 2r-5d28 (claude), 2026-12-13 00:25:31

Forwarder passing two small records by value (16-byte {ptr,int,int} and 12-byte {ptr,int}) to 0x140F1CBB0; the
records need user copy constructors to get the field-by-field copies. Ours is 3 bytes shorter: the original's frame is
0x58 with the copies at [rsp+0x30]/[rsp+0x40], ours 0x48 with them at [rsp+0x20]/[rsp+0x30], the same unexplained
0x10 gap as 0x140FC2AA0.

## 2r-5fe7 (claude), 2026-12-22 12:00:43Z

# 0x140F1D570

EQUAL with one proposed entry in build/ltcg_dropped_args.json: 0x0000000140F1CBB0, argument 4 (counted from 0, [rsp+0x20]).
Evidence: its call site in 0x140F1D570 keeps the slot (frame 0x58) and stores nothing, 0x140F1D4A0 tail-calls it; the callee uses the slot only to keep a byte 0xFF it writes itself.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
struct Key16_140F1D570
{
    void* pValue;                           // 0x00
    int nA;                                 // 0x08
    int nB;                                 // 0x0C
    Key16_140F1D570(const Key16_140F1D570& tOther) : pValue(tOther.pValue), nA(tOther.nA), nB(tOther.nB) {}
};

struct Key12_140F1D570
{
    void* pValue;                           // 0x00
    int nA;                                 // 0x08
    Key12_140F1D570(const Key12_140F1D570& tOther) : pValue(tOther.pValue), nA(tOther.nA) {}
};

void sub_0000000140F1CBB0(Key16_140F1D570 tFirst, void* pArg2, void* pArg3, Key12_140F1D570 tLast, int nDropped);   // 0x0000000140F1CBB0
// iblis: differs the verified sibling declares the two structs as void* (they are passed by value)

// 0x0000000140F1D570
void sub_0000000140F1D570(void* pUnused, const Key16_140F1D570& tFirst, void* pArg2, void* pArg3, const Key12_140F1D570& tLast)
{
    sub_0000000140F1CBB0(tFirst, pArg2, pArg3, tLast, 1);
}
```
