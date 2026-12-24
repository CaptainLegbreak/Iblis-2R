class Handler_1412F7B30
{
public:
    virtual void Unused00();
    virtual void Notify(int nEvent);
};

class Source_1412F7B30
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual bool IsReady();

    char pad08[0x60];                       // 0x08
    void* pRegistry;                        // 0x68
};

struct Owner_1412F7B30
{
    void* pUnused00;                        // 0x00
    Source_1412F7B30* pSource;              // 0x08
};

Handler_1412F7B30* sub_00000001413141F0(unsigned long long nHash, void* pRegistry);   // 0x00000001413141F0

// 0x00000001412F7B30
bool sub_00000001412F7B30(Owner_1412F7B30* pOwner)
{
    if (!pOwner->pSource->IsReady())
        return false;

    void* pRegistry = pOwner->pSource->pRegistry;
    Handler_1412F7B30* pHandler = sub_00000001413141F0(0xF161A0E879A82EB2ull, pRegistry);
    pHandler->Notify(10);
    return true;
}
