struct Manager_C84210;
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
void sub_0000000140C95A90(unsigned long long nIndex);   // 0x0000000140C95A90

struct Slot_14006C640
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
struct Owner_140069620;
struct Owner_140069780;
struct Slot_140C87040;
struct Slot_140C873D0;
Entry* sub_0000000140069570(Owner* pOwner);   // 0x0000000140069570
// iblis: differs its own unit returns the entry, which this caller marks; the other declaration drops it
Slot_140C87040* sub_0000000140069620(Owner_140069620* pOwner);   // 0x0000000140069620
Entry* sub_00000001400696D0(Owner* pOwner);   // 0x00000001400696D0
Slot_140C873D0* sub_0000000140069780(Owner_140069780* pOwner);   // 0x0000000140069780
Entry* sub_0000000140069830(Owner* pOwner);   // 0x0000000140069830

struct Change_14006C640
{
    int nKind;                              // 0x00
};

// Marks the entry that is being filled in the list of the given kind as ready, and tells the list's listeners.
// 0x000000014006C640
void sub_000000014006C640(void* pUnused, const Change_14006C640* pChange)
{
    switch (pChange->nKind)
    {
    case 0:
        ((Slot_14006C640*)sub_0000000140069830((Owner*)((char*)sub_0000000140C84210() + 0x2848)))->nState38 = 2;
        sub_0000000140C95A90(0x24);
        break;
    case 1:
        ((Slot_14006C640*)sub_0000000140069780((Owner_140069780*)((char*)sub_0000000140C84210() + 0x2B08)))->nState30 = 2;
        sub_0000000140C95A90(0x25);
        break;
    case 2:
        ((Slot_14006C640*)sub_00000001400696D0((Owner*)((char*)sub_0000000140C84210() + 0x2D78)))->nState38 = 2;
        sub_0000000140C95A90(0x26);
        break;
    case 3:
        ((Slot_14006C640*)sub_0000000140069620((Owner_140069620*)((char*)sub_0000000140C84210() + 0x3038)))->nState30 = 2;
        sub_0000000140C95A90(0x27);
        break;
    case 4:
        ((Slot_14006C640*)sub_0000000140069570((Owner*)((char*)sub_0000000140C84210() + 0x32A8)))->nState40 = 2;
        sub_0000000140C95A90(0x28);
        break;
    }
}
