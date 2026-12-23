struct Message_00000001411B22B0
{
    Message_00000001411B22B0(const Message_00000001411B22B0& from);   // 0x00000001411B1B10
};
struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BDFA0[];   // 0x00000001417BDFA0
struct Data1410FBFB0
{
    Payload_14113D830 tHead;      // 0x00
    char _unk0x10[0x18];          // 0x10
    char tBody[0x40];             // 0x28
    unsigned long long nTail;     // 0x68

    Data1410FBFB0(const Data1410FBFB0& other)
        : tHead(other.tHead)
    {
        new (tBody) Message_00000001411B22B0(*(const Message_00000001411B22B0*)other.tBody);
        nTail = other.nTail;
    }
};
struct Source1410FBFB0
{
    unsigned long long nId;
    Data1410FBFB0 tData;
};
struct Event1410FBFB0
{
    void** pVTable;
    unsigned long long nId;
    Data1410FBFB0 tData;
};

// Constructor from the message: copies the id and the data block (head by its copy constructor, body, tail; the data
// block's inline copy constructor keeps &pSource->tData in rbx), then sets
// the final vtable.
// 0x00000001410FBFB0
Event1410FBFB0* sub_00000001410FBFB0(Event1410FBFB0* pEvent, const Source1410FBFB0* pSource)
// iblis: differs returns this, as constructors do
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    new (&pEvent->tData) Data1410FBFB0(pSource->tData);
    pEvent->pVTable = g_00000001417BDFA0;
    return pEvent;
}
