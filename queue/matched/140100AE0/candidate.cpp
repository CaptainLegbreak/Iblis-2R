#pragma pack(push, 1)
struct Key_100AE0
{
    unsigned char nKind;
    unsigned char nSub;
    int nId;
};
#pragma pack(pop)

void* sub_000000014006DD30(int nId, unsigned char nSub);   // 0x000000014006DD30
void sub_00000001400C5930(void* pEntry);   // 0x00000001400C5930

// 0x0000000140100AE0
void sub_0000000140100AE0(const Key_100AE0* pKey)
{
    Key_100AE0 tKey = *pKey;
    void* pEntry = sub_000000014006DD30(tKey.nId, tKey.nSub);
    if (pEntry)
        sub_00000001400C5930(pEntry);
}
