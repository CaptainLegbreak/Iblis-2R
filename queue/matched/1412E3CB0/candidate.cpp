struct Key_1412E3CB0
{
    int nHigh;                  // 0x00
    int nLow;                   // 0x04
};

class Registry_1412E3CB0
{
public:
    bool sub_00000001412AD6C0(void* pItem);   // 0x00000001412AD6C0
};

class Listener_1412E3CB0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Notify28(void* pItem);
    virtual void Notify30(void* pItem);
};

struct Host_1412E3CB0
{
    char pad00[0x30];           // 0x00
    Listener_1412E3CB0 listener;      // 0x30
    char pad38[0x40];           // 0x38
    Registry_1412E3CB0 registry;      // 0x70
};

class Handler_1412E3CB0
{
public:
    void* pVtbl;                // 0x00
    Host_1412E3CB0* pHost;            // 0x08
    void* pItem;                // 0x10
    char pad18[0x38];           // 0x18
    void* pOther;               // 0x50

    void sub_00000001412E3CB0(const Key_1412E3CB0* pKey);
};

// On a null key, tells the host's listener when the item is registered.
// 0x00000001412E3CB0
void Handler_1412E3CB0::sub_00000001412E3CB0(const Key_1412E3CB0* pKey)
{
    if (pKey->nHigh != 0 || pKey->nLow != 0)
        return;
    if (!pHost->registry.sub_00000001412AD6C0(pItem))
        return;
    pHost->listener.Notify30(pOther);
}
