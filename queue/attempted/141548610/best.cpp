struct D2RecordStrc
{
    void* pUnknown;                         // 0x00
    char tInner[8];                         // 0x08
};

bool sub_000000014154DB3C(void* pInner);   // 0x000000014154DB3C

// 0x0000000141548610
bool sub_0000000141548610(D2RecordStrc* pRecord)
{
    return sub_000000014154DB3C(pRecord->tInner) != 0;
}
