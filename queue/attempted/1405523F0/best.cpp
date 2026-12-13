// Registers a function-local static callback slot with a registry and hands back a pointer to the slot.

struct Node_1405523F0;

struct Registry_0000000140578D40
{
    char pad00[0x80];
    Node_1405523F0* pHead;   // 0x80
};

Registry_0000000140578D40* sub_0000000140578D40();   // 0x0000000140578D40
void sub_00000001405798F0();   // 0x00000001405798F0
void sub_0000000140587E50();   // 0x0000000140587E50
void sub_0000000140587FF0();   // 0x0000000140587FF0

struct Slot_1405523F0
{
    Slot_1405523F0()
    {
        p18 = nullptr;
        b20 = false;
        pfn28 = sub_00000001405798F0;
        pfn30 = sub_0000000140587E50;
        pfn38 = sub_0000000140587FF0;
    }

    void* p18;             // 0x18
    bool b20;              // 0x20
    void (*pfn28)();       // 0x28
    void (*pfn30)();       // 0x30
    void (*pfn38)();       // 0x38
};

struct Node_1405523F0
{
    explicit Node_1405523F0(Registry_0000000140578D40* p)
    {
        n00 = 0;
        pRegistry = p;
        pNext = nullptr;
    }

    int n00;                               // 0x00
    Registry_0000000140578D40* pRegistry;  // 0x08
    Node_1405523F0* pNext;                 // 0x10
    Slot_1405523F0 slot;                   // 0x18
};

struct Handle_1405523F0
{
    Slot_1405523F0* pSlot;
};

// 0x00000001405523F0
Handle_1405523F0* sub_00000001405523F0(void* pUnused, Handle_1405523F0* pResult, int n)
{
    Registry_0000000140578D40* pRegistry = sub_0000000140578D40();
    static Node_1405523F0 s_node(pRegistry);
    s_node.n00 = n;
    s_node.pNext = pRegistry->pHead;
    pRegistry->pHead = &s_node;
    pResult->pSlot = &s_node.slot;
    return pResult;
}
