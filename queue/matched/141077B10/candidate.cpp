struct Message_000000014112DBF0
{
    Message_000000014112DBF0(const Message_000000014112DBF0& from);   // 0x000000014112D450
};
struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D09F0[];   // 0x00000001416D09F0
struct Data1410FBFB0
{
    Payload_1410B91F0 tHead;      // 0x00
    char _unk0x10[0x18];          // 0x10
    char tBody[0x40];             // 0x28
    unsigned long long nTail;     // 0x68

    Data1410FBFB0(const Data1410FBFB0& other)
        : tHead(other.tHead)
    {
        new (tBody) Message_000000014112DBF0(*(const Message_000000014112DBF0*)other.tBody);
        nTail = other.nTail;
    }
};
struct Source1410FBFB0
{
    unsigned long long nId;
    Data1410FBFB0 tData;
};
struct Event141077B10
{
    void** pVTable;
    unsigned long long nId;
    Data1410FBFB0 tData;
};

// Constructor from the message: copies the id and the data block (head by its copy constructor, body, tail; the data
// block's inline copy constructor keeps &pSource->tData in rbx), then sets
// the final vtable.
// 0x0000000141077B10
Event141077B10* sub_0000000141077B10(Event141077B10* pEvent, const Source1410FBFB0* pSource)
// iblis: differs returns this, as constructors do
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    new (&pEvent->tData) Data1410FBFB0(pSource->tData);
    pEvent->pVTable = g_00000001416D09F0;
    return pEvent;
}
