// True when the UI property store (0x1408461C0) holds the property 0x825996A80BE4B12E (0x1402B9E90) and its flag
// (+0x08) is set. Written from the disassembly.

struct Unk_14010F420_UI;

struct sub_00000001402BABB0_Property
{
    char _unk0x00[0x8];
    bool bValue;                                     // +0x08
};

Unk_14010F420_UI* sub_00000001408461C0();   // 0x00000001408461C0
sub_00000001402BABB0_Property* sub_00000001402B9E90(Unk_14010F420_UI* pStore, unsigned long long nHash);   // 0x00000001402B9E90

// 0x00000001402BABB0
bool sub_00000001402BABB0()
{
    Unk_14010F420_UI* pStore = sub_00000001408461C0();
    sub_00000001402BABB0_Property* pProperty = sub_00000001402B9E90(pStore, 0x825996A80BE4B12E);
    return pProperty && pProperty->bValue;
}
