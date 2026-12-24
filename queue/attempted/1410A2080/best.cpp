struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Key_1410A16F0
{
    char unk0x00[0x18];
    int nId; // 0x18
};

struct Ref_1410A16F0
{
    char unk0x00[0x18];
    Key_1410A16F0* pKey; // 0x18
    static Ref_1410A16F0* default_instance_;   // 0x0000000141D207E0

    const Key_1410A16F0& key() const
    {
        return pKey ? *pKey : *default_instance_->pKey;
    }
};

struct Link_1410A16F0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    char unk0x18[0x20 - 0x18];
    Ref_1410A16F0* pFrom; // 0x20
    Ref_1410A16F0* pTo;   // 0x28
    char unk0x30[0x08];
    static Link_1410A16F0* default_instance_;  // 0x0000000141D20778

    bool has_from() const { return (_has_bits_[0] >> 1) & 1; }
    bool has_to() const { return (_has_bits_[0] >> 2) & 1; }
    const Ref_1410A16F0& from() const
    {
        return pFrom ? *pFrom : *default_instance_->pFrom;
    }
    const Ref_1410A16F0& to() const
    {
        return pTo ? *pTo : *default_instance_->pTo;
    }
};

struct Message_1410A2080
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    char unk0x18[0x28 - 0x18];
    Link_1410A16F0* pLink;                  // 0x28
    static Message_1410A2080* default_instance_;   // 0x0000000141D20AA8
    // iblis: differs the default instance of this message; seen through the type this unit names

    bool has_link() const { return (_has_bits_[0] >> 2) & 1; }
    const Link_1410A16F0& link() const
    {
        return pLink ? *pLink : *default_instance_->pLink;
    }
};

struct Entry_1410A2A10;
struct Vector_1410A2A10
{
    void PushBack(const Entry_1410A2A10& tValue);   // 0x00000001410A2A10
};

struct Argument_14106F9F0;
struct Event_14106F9F0
{
    void Broadcast(Argument_14106F9F0& tA, Argument_14106F9F0& tB);   // 0x000000014106F9F0
};

struct Graph_1410A16F0
{
    char unk0x00[0x10];
    char tSelf[0xF8 - 0x10];                // 0x10
    Link_1410A16F0* pLinks;    // 0xF8
    unsigned long long nLinks; // 0x100
    char unk0x108[0x198 - 0x108];
    char tSection[0x28];                    // 0x198

    bool AddLink(const struct Message_1410A2080* pMessage, Event_14106F9F0* pEvent);
};

Link_1410A16F0* sub_00000001410A16F0(Graph_1410A16F0* pGraph, const Key_1410A16F0* pFrom, const Key_1410A16F0* pTo);   // 0x00000001410A16F0

// Adds the message's link to the graph when it names both ends and the graph has no link between them yet, then tells
// the listeners. Returns whether it was added.
// 0x00000001410A2080
bool Graph_1410A16F0::AddLink(const Message_1410A2080* pMessage, Event_14106F9F0* pEvent)
{
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)this->tSection);
    bool bAdded;
    if (pMessage->has_link())
    {
        Link_1410A16F0* pLink = pMessage->pLink;
        Message_1410A2080* pDefault = Message_1410A2080::default_instance_;
        if ((pLink ? *pLink : *pDefault->pLink).has_to() && (pLink ? *pLink : *pDefault->pLink).has_from())
        {
            if (sub_00000001410A16F0(this, &pMessage->link().from().key(), &pMessage->link().to().key()) == this->pLinks + this->nLinks)
            {
                ((Vector_1410A2A10*)&this->pLinks)->PushBack((const Entry_1410A2A10&)(pLink ? *pLink : *pDefault->pLink));
                pEvent->Broadcast(*(Argument_14106F9F0*)this->tSelf, *(Argument_14106F9F0*)&pMessage->link());
                bAdded = true;
                goto done;
            }
        }
    }
    bAdded = false;
done:
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)this->tSection);
    return bAdded;
}
