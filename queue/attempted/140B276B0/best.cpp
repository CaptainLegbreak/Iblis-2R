// Destroys the table: its two lists, then its 515 slots from last to first.
struct sub_0000000140B276B0_Slot
{
    char unk0x00[0x28];

    ~sub_0000000140B276B0_Slot() noexcept(false);   // 0x0000000140B221E0
};

struct sub_0000000140B276B0_List
{
    char unk0x00[0x18];

    ~sub_0000000140B276B0_List();   // 0x0000000140B22230
};

struct sub_0000000140B276B0_Table
{
    void* unk0x00;                                  // +0x00
    sub_0000000140B276B0_Slot aSlots[0x203];        // +0x08
    sub_0000000140B276B0_List tFirst;               // +0x5080
    sub_0000000140B276B0_List tSecond;              // +0x5098

    ~sub_0000000140B276B0_Table();
};

// 0x0000000140B276B0
sub_0000000140B276B0_Table::~sub_0000000140B276B0_Table()
{
}
