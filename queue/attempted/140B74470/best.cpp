struct Range_140B74470
{
    unsigned long long nStart;              // 0x00
    unsigned int nSize;                     // 0x08
};
struct Edge_140B74470
{
    unsigned long long nAt;                 // 0x00
    int nDelta;                             // 0x08

    Edge_140B74470() : nAt(0), nDelta(0) {}
    Edge_140B74470(unsigned long long n, int d) : nAt(n), nDelta(d) {}
};
struct Allocator_140B74470
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
struct Metrics_140B74470;
void sub_0000000140B69270(Metrics_140B74470* pMetrics, const void* pUnused, const char* szName, unsigned int nUnused, float fValue);   // 0x0000000140B69270
// iblis: differs this unit's own types for the same values
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
struct KeyState_140B74470
{
    Allocator_140B74470* pAllocator;                // 0x00
    Metrics_140B74470* pMetrics;                    // 0x08
    bool bResident;                         // 0x10
    Range_140B74470 tRange;                         // 0x18
    unsigned long long aInline[32];         // 0x28
    Edge_140B74470* pEdges;                         // 0x128
    unsigned int nEdges;                    // 0x130
    unsigned int nCapacity;                 // 0x134

    void sub_0000000140B74200(const Range_140B74470* pRange, bool bAdd);   // 0x0000000140B74200
    void sub_0000000140B74470(unsigned char nType, const Range_140B74470* pUpdate);   // 0x0000000140B74470
};

// Applies one update record to what is known of a key: which range it has, and which parts of that are resident.
// 0x0000000140B74470
void KeyState_140B74470::sub_0000000140B74470(unsigned char nType, const Range_140B74470* pUpdate)
{
    switch (nType)
    {
    case 1:
        bResident = true;
        tRange = *pUpdate;
        nEdges = 0;
    case 6:
        sub_0000000140B74200(pUpdate, true);
        return;
    case 2:
        bResident = true;
        tRange = *pUpdate;
        nEdges = 0;
        return;
    case 3:
        bResident = false;
        tRange.nStart = 0;
        tRange.nSize = 0;
        nEdges = 0;
        return;
    case 4:
        sub_0000000140B69270(pMetrics, nullptr, "dynamic_container.key_state.mark_fully_resident", 0, 1.0f);
        nEdges = 0;
        sub_0000000140B74200(&tRange, true);
        return;
    case 5:
        sub_0000000140B69270(pMetrics, nullptr, "dynamic_container.key_state.mark_fully_nonresident", 0, 1.0f);
        nEdges = 0;
        return;
    case 7:
        sub_0000000140B74200(pUpdate, false);
        return;
    case 0:
    default:
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Unexpected key update type '%u'", nType);
        return;
    }
}
