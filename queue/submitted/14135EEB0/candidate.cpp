class Sink_14135EEB0
{
public:
    virtual void Unused00();
    virtual void Write(void* pData, void* pContext);
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Flush(void* pContext);
};

struct Owner_14135EEB0
{
    char pad00[0xA0];                       // 0x00
    Sink_14135EEB0 tSink;                   // 0xA0
};

struct Job_14135EEB0
{
    void* pUnused00;                        // 0x00
    Owner_14135EEB0* pOwner;                // 0x08
    void* pUnused10;                        // 0x10
    void* pData;                            // 0x18
    void* pContext;                         // 0x20
};

// 0x000000014135EEB0
int sub_000000014135EEB0(Job_14135EEB0* pJob)
{
    Owner_14135EEB0* pOwner = pJob->pOwner;
    void* pContext = pJob->pContext;
    pOwner->tSink.Write(pJob->pData, pContext);
    pOwner->tSink.Flush(pContext);
    return 0;
}
