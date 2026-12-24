struct D2ItemStrc
{
    char unk0x00[0x08];
    int n8;                                 // 0x08
};

struct D2UnknownStrc
{
    char unk0x00[0x58];
    D2ItemStrc* p58;                        // 0x58
};

// 0x0000000140A73220
bool sub_0000000140A73220(D2UnknownStrc* pThis)
{
    D2ItemStrc* pItem = pThis->p58;
    return (pItem ? pItem->n8 : (int)(__int64)pItem) == 0;
}
