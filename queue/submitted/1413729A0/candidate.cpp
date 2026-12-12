struct Key_1413729A0
{
    int nHigh;                  // 0x00
    int nLow;                   // 0x04
};

class Registry_1413729A0
{
public:
    bool sub_0000000141334190(void* pItem);   // 0x0000000141334190
};

class Listener_1413729A0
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

struct Host_1413729A0
{
    char pad00[0x30];           // 0x00
    Listener_1413729A0 listener;      // 0x30
    char pad38[0x38];           // 0x38
    Registry_1413729A0 registry;      // 0x70
};

class Handler_1413729A0
{
public:
    void* pVtbl;                // 0x00
    Host_1413729A0* pHost;            // 0x08
    void* pItem;                // 0x10
    char pad18[0x38];           // 0x18
    void* pOther;               // 0x50

    void sub_00000001413729A0(const Key_1413729A0* pKey);
};

// On a null key, tells the host's listener when the item is registered.
// 0x00000001413729A0
void Handler_1413729A0::sub_00000001413729A0(const Key_1413729A0* pKey)
{
    if (pKey->nHigh != 0 || pKey->nLow != 0)
        return;
    if (!pHost->registry.sub_0000000141334190(pItem))
        return;
    pHost->listener.Notify30(pOther);
}
