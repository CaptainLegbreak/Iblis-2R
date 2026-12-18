// Returns the address of the global 0x1427D7848.

struct D2AllocatorStrc
{
    char _unk0x00[0x08];
};

extern D2AllocatorStrc g_00000001427D7848;   // 0x00000001427D7848

// 0x0000000140A20C80
D2AllocatorStrc* sub_0000000140A20C80()
{
    return &g_00000001427D7848;
}
