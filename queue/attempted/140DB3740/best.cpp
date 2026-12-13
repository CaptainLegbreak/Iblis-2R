struct Item_140DB3740
{
    virtual void Slot000(); virtual void Slot008(); virtual void Slot010(); virtual void Slot018();
    virtual void Slot020(); virtual void Slot028(); virtual void Slot030(); virtual void Slot038();
    virtual void Slot040(); virtual void Slot048(); virtual void Slot050(); virtual void Slot058();
    virtual void Slot060(); virtual void Slot068(); virtual void Slot070(); virtual void Slot078();
    virtual void Slot080(); virtual void Slot088(); virtual void Slot090(); virtual void Slot098();
    virtual void Slot0A0(); virtual void Slot0A8(); virtual void Slot0B0(); virtual void Slot0B8();
    virtual void Slot0C0(); virtual void Slot0C8(); virtual void Slot0D0(); virtual void Slot0D8();
    virtual void Slot0E0(); virtual void Slot0E8(); virtual void Slot0F0(); virtual void Slot0F8();
    virtual void Slot100(); virtual void Slot108(); virtual void Slot110();
    virtual void Notify(void* pArg);   // slot 0x118
};

struct Owner_140DB3740
{
    char pad0[0xC0];
    int nItems;                    // 0xC0
    Item_140DB3740* apItems[1];    // 0xC8
};

// Passes the argument to the first item (only one slot is in use).
// 0x0000000140DB3740
void sub_0000000140DB3740(Owner_140DB3740* pOwner, void* pArg)
{
    for (int i = 0; i < pOwner->nItems; ++i)
    {
        if (i >= 1)
            break;
        pOwner->apItems[i]->Notify(pArg);
    }
}
