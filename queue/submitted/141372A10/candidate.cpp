struct Key_141372A10
{
    int nHigh;                  // 0x00
    int nLow;                   // 0x04
};

class Registry_141372A10
{
public:
    bool sub_0000000141334190(void* pItem);   // 0x0000000141334190
};

class Listener_141372A10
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

struct Host_141372A10
{
    char pad00[0x30];           // 0x00
    Listener_141372A10 listener;      // 0x30
    char pad38[0x38];           // 0x38
    Registry_141372A10 registry;      // 0x70
};

class Handler_141372A10
{
public:
    void* pVtbl;                // 0x00
    Host_141372A10* pHost;            // 0x08
    void* pItem;                // 0x10
    char pad18[0x38];           // 0x18
    void* pOther;               // 0x50

    void sub_0000000141372A10(const Key_141372A10* pKey);
};

// On a null key, tells the host's listener when the item is registered.
// 0x0000000141372A10
void Handler_141372A10::sub_0000000141372A10(const Key_141372A10* pKey)
{
    if (pKey->nHigh != 0 || pKey->nLow != 0)
        return;
    if (!pHost->registry.sub_0000000141334190(pItem))
        return;
    pHost->listener.Notify28(pItem);
}
