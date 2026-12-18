// Source/D2Client/UI/Widgets/VendorPanel.cpp
// The vendor unit: reads the unit id through 0x14010F150 and finds the unit (type 1, monster); null when there is
// none. Written from the disassembly.

struct D2UnitStrc;

bool sub_000000014010F150(int* pUnitId);   // 0x000000014010F150
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0

// The original takes one parameter it does not use (its local sits in rdx's home slot).
// 0x000000014023FCE0
D2UnitStrc* sub_000000014023FCE0(void* pUnused)
{
    int nUnitId;
    if (sub_000000014010F150(&nUnitId))
    {
        return sub_000000014009A5D0_FindUnit(nUnitId, 1);
    }

    return nullptr;
}
