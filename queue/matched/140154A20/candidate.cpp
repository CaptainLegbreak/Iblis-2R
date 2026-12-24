// Source by chat 2r-c9q2 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct sub_0000000140154A20Result
{
    sub_0000000140154A20Result() {}
    void* pNode;
    void* pPrev;
    void* pNext;
    bool bInserted;
};

struct sub_0000000140154A20Table
{
    sub_0000000140154A20Result Emplace(const int& nKey);   // 0x000000014011B010
};

struct sub_0000000140154A20Owner
{
    char pad0[0x38];
    sub_0000000140154A20Table table;
};

struct sub_0000000140154A20Strc
{
    void* pUnk0;
    sub_0000000140154A20Owner* pOwner;
};

// 0x0000000140154A20
void sub_0000000140154A20(sub_0000000140154A20Strc* p, const int* pKey)
{
    int nKey = *pKey;
    if (nKey)
    {
        sub_0000000140154A20Owner* pOwner = p->pOwner;
        pOwner->table.Emplace(nKey);
    }
}
