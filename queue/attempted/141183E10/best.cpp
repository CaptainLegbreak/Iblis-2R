// True unless flag bit 6 is set and the handler (own, or the default's) says no.
struct Handler_141183E10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Check();   // 0x20
};

struct Owner_141183E10
{
    char unk0x00[0x30];
    Handler_141183E10* pHandler;   // 0x30
};

struct Object_141183E10
{
    char unk0x00[0x10];
    unsigned int nFlags;           // 0x10
    char unk0x14[0x30 - 0x14];
    Handler_141183E10* pHandler;   // 0x30
};

extern Owner_141183E10* g_0000000141E0F880;   // 0x0000000141E0F880

// 0x0000000141183E10
bool sub_0000000141183E10(Object_141183E10* pObject)
{
    unsigned short nFlags = (unsigned short)pObject->nFlags;
    if ((nFlags >> 6) & 1)
    {
        Handler_141183E10* pHandler = pObject->pHandler;
        if (!pHandler)
            pHandler = g_0000000141E0F880->pHandler;
        if (!pHandler->Check())
            return false;
    }
    return true;
}
