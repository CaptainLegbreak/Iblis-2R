struct Sink_140953250;
struct Key_140953250;
struct sub_0000000140037B00_StringData;
extern sub_0000000140037B00_StringData* g_0000000141E27058;   // 0x0000000141E27058
void sub_0000000140953250(Sink_140953250* pSink, const Key_140953250* pKey, float fValue);   // 0x0000000140953250
int sub_0000000140548B70();   // 0x0000000140548B70

struct Slot_1405FC5E0 { Sink_140953250* pSink; char pad[0x28]; };   // 0x30 bytes
struct Pool_1405FC5E0
{
    void* pVtbl;                            // 0x00
    unsigned int** ppSparse;                // 0x08
    char pad10[0x38 - 0x10];
    Slot_1405FC5E0* pDense;                 // 0x38
};
struct PoolData_1405FC5E0 { char pad[0x20]; Pool_1405FC5E0* pPool; };   // 0x28 bytes
struct Registry_1405FC5E0
{
    PoolData_1405FC5E0* pPoolsBegin;        // 0x00
    PoolData_1405FC5E0* pPoolsEnd;          // 0x08
    char pad10[0x30 - 0x10];
    unsigned int* pEntitiesBegin;           // 0x30
    unsigned int* pEntitiesEnd;             // 0x38
    bool Valid(unsigned int nEntity) const
    {
        unsigned long long nIndex = nEntity & 0xFFFFF;
        return nIndex < (unsigned long long)(pEntitiesEnd - pEntitiesBegin) && pEntitiesBegin[nIndex] == nEntity;
    }
    Pool_1405FC5E0* Pool() const
    {
        unsigned long long nType = (unsigned int)sub_0000000140548B70();
        return nType < (unsigned long long)(pPoolsEnd - pPoolsBegin) && pPoolsBegin[nType].pPool ? pPoolsBegin[nType].pPool : 0;
    }
    Slot_1405FC5E0& Get(unsigned int nEntity) const
    {
        Pool_1405FC5E0* pPool = Pool();
        return pPool->pDense[pPool->ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    }
};
struct World_1406DB100 { char pad[0x68]; Registry_1405FC5E0* pRegistry; };
void* sub_00000001406DB100();   // 0x00000001406DB100

struct Event_1405FC5E0 { int nId; float fValue; };

struct Node_1405FC5E0
{
    char pad00[0x64];
    unsigned int nEntity;                   // 0x64
    int nCurrent;                           // 0x68
    void Apply(const Event_1405FC5E0* pEvent, bool bForce);
    void Leave(const bool& bQuiet);   // 0x00000001405FC700
    void Fallback(const Event_1405FC5E0* pEvent, bool bForce);   // 0x00000001405FC350
};

// 0x00000001405FC5E0
void Node_1405FC5E0::Apply(const Event_1405FC5E0* pEvent, bool bForce)
{
    if (pEvent->nId != nCurrent && nCurrent != -1)
        Leave(false);
    struct Holder { Registry_1405FC5E0* v; } tRegistry;   // read through a reference: gives the original's register choice
    tRegistry.v = ((World_1406DB100*)sub_00000001406DB100())->pRegistry;
    Registry_1405FC5E0*& pRegistry = tRegistry.v;
    if (pRegistry->Valid(nEntity))
    {
        Sink_140953250* pSink = pRegistry->Get(nEntity).pSink;
        if (pSink)
            sub_0000000140953250(pSink, (Key_140953250*)&g_0000000141E27058, pEvent->fValue);
    }
    else
        Fallback(pEvent, bForce);
}
