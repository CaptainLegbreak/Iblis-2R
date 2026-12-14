extern int g_0000000141EDB0E4;   // 0x0000000141EDB0E4

struct Item_1401414C0;

struct Node_1401414C0
{
    Item_1401414C0* pItem;      // 0x00
    Node_1401414C0* pNext;      // 0x08
};

struct Owner_1401414C0
{
    char unk0x00[0xC0];
    Node_1401414C0* pFirst;     // 0xC0
};

int sub_00000001400AB780(int nIndex);   // 0x00000001400AB780
bool sub_000000014010FEE0(Item_1401414C0* pItem, int nValue);   // 0x000000014010FEE0
const char* sub_00000001407C0760();   // 0x00000001407C0760
void sub_00000001407C0350(int nKind, const char* pFile, const char* pWhere, int nLine);   // 0x00000001407C0350
void sub_00000001415765C8(int nCode);   // 0x00000001415765C8

// Returns the owner's first item that matches the record value for the index, when the feature is on.
// 0x00000001401414C0
Item_1401414C0* sub_00000001401414C0(Owner_1401414C0* pOwner, int nIndex)
{
    if (g_0000000141EDB0E4)
    {
        int nValue = sub_00000001400AB780(nIndex);
        if (!pOwner)
        {
            sub_00000001407C0350(6, nullptr, sub_00000001407C0760(), 0);
            sub_00000001415765C8(-1);
        }
        for (Node_1401414C0* pNode = pOwner->pFirst; pNode; pNode = pNode->pNext)
        {
            Item_1401414C0* pItem = pNode->pItem;
            if (sub_000000014010FEE0(pItem, nValue))
                return pItem;
        }
    }
    return nullptr;
}
