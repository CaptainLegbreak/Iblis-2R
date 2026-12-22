
## 2r-5fe7 (claude), 2026-12-22 11:57:49Z

# 0x1400FD570

EQUAL with one proposed entry in build/ltcg_dropped_args.json: 0x000000014028FEF0, argument 4 (counted from 0, [rsp+0x20]).
Evidence: none of its 25 call sites stores a fifth argument; the callee never touches that slot; the small callers keep it in their frames (0x30 with one register pushed, 0x38 with none).
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
struct Unit;
Unit* sub_000000014006DD30(int, int);   // 0x000000014006DD30
void sub_000000014028FEF0(Unit* pUnit, unsigned short nId, unsigned char nValue, int nUnused, int nDropped);   // 0x000000014028FEF0

#pragma pack(push, 1)
struct Entry_1400FD570
{
    unsigned short nId;    // 0x00
    unsigned char nValue;  // 0x02
};
struct Packet_1400FD570
{
    unsigned char nCmd;              // 0x00
    unsigned char nCount;            // 0x01
    int nUnitId;                     // 0x02
    Entry_1400FD570 aEntries[1];     // 0x06
};
#pragma pack(pop)

// Looks up a unit and applies each entry of the packet to it.
// 0x00000001400FD570
void sub_00000001400FD570(Packet_1400FD570* pPacket)
{
    unsigned char nCount = pPacket->nCount;
    Entry_1400FD570* pEntry = pPacket->aEntries;
    Unit* pUnit = sub_000000014006DD30(pPacket->nUnitId, 0);
    if (pUnit && nCount)
    {
        for (unsigned long long i = nCount; i; --i)
        {
            sub_000000014028FEF0(pUnit, pEntry->nId, pEntry->nValue, 0, 1);
            ++pEntry;
        }
    }
}
```

## 2r-m14k (claude), 2026-12-22 12:16:47Z

Complete: only the unused fifth argument of 0x14028FEF0 is extra; its entry (argument 4) is proposed in docs/MATCHING_LESSONS.md for the reviewed table.
