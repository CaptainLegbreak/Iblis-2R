struct Manager_C84210;
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
void sub_0000000140C1A160(unsigned long long nIndex);   // 0x0000000140C1A160

struct Slot_140066CB0
{
    char pad00[0x30];
    int nState30;                           // 0x30
    int n34;                                // 0x34
    int nState38;                           // 0x38
    int n3C;                                // 0x3C
    int nState40;                           // 0x40
};
struct Owner;
struct Entry;
struct Owner_1400640D0;
struct Owner_140064230;
struct Slot_140C0B710;
struct Slot_140C0BAA0;
Entry* sub_0000000140064020(Owner* pOwner);   // 0x0000000140064020
// iblis: differs its own unit returns the entry, which this caller marks; the other declaration drops it
Slot_140C0B710* sub_00000001400640D0(Owner_1400640D0* pOwner);   // 0x00000001400640D0
Entry* sub_0000000140064180(Owner* pOwner);   // 0x0000000140064180
Slot_140C0BAA0* sub_0000000140064230(Owner_140064230* pOwner);   // 0x0000000140064230
Entry* sub_00000001400642E0(Owner* pOwner);   // 0x00000001400642E0

struct Change_140066CB0
{
    int nKind;                              // 0x00
};

// Marks the entry that is being filled in the list of the given kind as ready, and tells the list's listeners.
// 0x0000000140066CB0
void sub_0000000140066CB0(void* pUnused, const Change_140066CB0* pChange)
{
    switch (pChange->nKind)
    {
    case 0:
        ((Slot_140066CB0*)sub_00000001400642E0((Owner*)((char*)sub_0000000140C088E0() + 0x2848)))->nState38 = 2;
        sub_0000000140C1A160(0x24);
        break;
    case 1:
        ((Slot_140066CB0*)sub_0000000140064230((Owner_140064230*)((char*)sub_0000000140C088E0() + 0x2B08)))->nState30 = 2;
        sub_0000000140C1A160(0x25);
        break;
    case 2:
        ((Slot_140066CB0*)sub_0000000140064180((Owner*)((char*)sub_0000000140C088E0() + 0x2D78)))->nState38 = 2;
        sub_0000000140C1A160(0x26);
        break;
    case 3:
        ((Slot_140066CB0*)sub_00000001400640D0((Owner_1400640D0*)((char*)sub_0000000140C088E0() + 0x3038)))->nState30 = 2;
        sub_0000000140C1A160(0x27);
        break;
    case 4:
        ((Slot_140066CB0*)sub_0000000140064020((Owner*)((char*)sub_0000000140C088E0() + 0x32A8)))->nState40 = 2;
        sub_0000000140C1A160(0x28);
        break;
    }
}
