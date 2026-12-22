// iblis: eh:sc
// A 0x28-byte slot of the table.
struct Slot_140B276B0
{
    char unk0x00[0x28];

    ~Slot_140B276B0() noexcept(false);   // 0x0000000140B221E0
};

struct List_140B276B0
{
    char unk0x00[0x18];

    ~List_140B276B0();   // 0x0000000140B22230
};

// 515 slots and two lists; destroyed as the lists, then the slots from last to first.
struct Table_140B276B0
{
    void* unk0x00;                  // +0x00
    Slot_140B276B0 aSlots[0x203];   // +0x08
    List_140B276B0 tFirst;          // +0x5080
    List_140B276B0 tSecond;         // +0x5098

    ~Table_140B276B0() noexcept {}
};

// The owner; all it does is destroy its table.
struct Owner_140B276B0
{
    Table_140B276B0 tTable;

    ~Owner_140B276B0();
};

// 0x0000000140B276B0
Owner_140B276B0::~Owner_140B276B0()
{
}
