struct D2ItemDataStrc;
struct Unit
{
    int type;                               // 0x00
    char pad04[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x10
};
int sub_00000001400C5B40(Unit* p);          // 0x00000001400C5B40
Unit* sub_000000014016B260();               // 0x000000014016B260
void sub_000000014016B2D0();                // 0x000000014016B2D0
bool sub_000000014016B140(Unit* pItem);     // 0x000000014016B140
Unit* sub_0000000140073B10(int);            // 0x0000000140073B10
void sub_0000000140167BE0(Unit* pItem, bool b);   // 0x0000000140167BE0
struct Result_14016B660
{
    void* p00;
    bool b08;
};
void sub_000000014016B660(Unit* pItem, Unit* pPlayer, unsigned char nTarget, unsigned char nPage, bool b, Result_14016B660* pResult);   // 0x000000014016B660
void sub_000000014010F530(int, void*, void*, void*, bool);   // 0x000000014010F530
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct ItemPanel_140223B80
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual Unit* GetItem();                // 0xC0

    void Use(void* pUnused, unsigned char nTarget);
};

inline void Apply_140223B80(Unit* pItem, Unit* pPlayer, unsigned char nTarget)
{
    Result_14016B660 tResult;
    tResult.b08 = false;
    unsigned char nPage = (pItem->type == 4 && pItem->pItemData) ? ((unsigned char*)pItem->pItemData)[0x55] : 0xFF;
    sub_000000014016B660(pItem, pPlayer, nTarget, nPage, true, &tResult);
}

// 0x0000000140223B80
void ItemPanel_140223B80::Use(void* pUnused, unsigned char nTarget)
{
    Unit* pItem = GetItem();
    if (pItem && !sub_00000001400C5B40(pItem))
    {
        Unit* pPlayer;
        if (nTarget == 4)
        {
            pPlayer = sub_000000014016B260();
            if (!pPlayer)
            {
                sub_000000014016B2D0();
                goto fail;
            }
            if (!sub_000000014016B140(pItem))
                goto fail;
        }
        else
        {
            pPlayer = sub_0000000140073B10(g_PlayerIndex);
            if (!pPlayer)
                goto fail;
            if (nTarget == 0xFF)
            {
                sub_0000000140167BE0(pItem, true);
                return;
            }
        }
        Apply_140223B80(pItem, pPlayer, nTarget);
        return;
    }
fail:
    sub_000000014010F530(3, 0, 0, 0, false);
}
