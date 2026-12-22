struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Key_141125E20
{
    char unk0x00[0x18];
    int nId; // 0x18
};

struct Ref_141125E20
{
    char unk0x00[0x18];
    Key_141125E20* pKey; // 0x18
    static Ref_141125E20* default_instance_;   // 0x0000000141E0F9A0

    const Key_141125E20& key() const
    {
        return pKey ? *pKey : *default_instance_->pKey;
    }
};

struct Link_141125E20
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    char unk0x18[0x20 - 0x18];
    Ref_141125E20* pFrom; // 0x20
    Ref_141125E20* pTo;   // 0x28
    char unk0x30[0x08];
    static Link_141125E20* default_instance_;  // 0x0000000141E0F9E8

    bool has_from() const { return (_has_bits_[0] >> 1) & 1; }
    bool has_to() const { return (_has_bits_[0] >> 2) & 1; }
    const Ref_141125E20& from() const
    {
        return pFrom ? *pFrom : *default_instance_->pFrom;
    }
    const Ref_141125E20& to() const
    {
        return pTo ? *pTo : *default_instance_->pTo;
    }
};

struct Message_1411267B0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    char unk0x18[0x28 - 0x18];
    Link_141125E20* pLink;                  // 0x28
    static Message_1411267B0* default_instance_;   // 0x0000000141E0FCA8
    // iblis: differs the default instance of this message; seen through the type this unit names

    bool has_link() const { return (_has_bits_[0] >> 2) & 1; }
    const Link_141125E20& link() const
    {
        return pLink ? *pLink : *default_instance_->pLink;
    }
};

struct Entry_141127140;
struct Vector_141127140
{
    void PushBack(const Entry_141127140& tValue);   // 0x0000000141127140
};

struct Argument_1410F3CD0;
struct Event_1410F3CD0
{
    void Broadcast(Argument_1410F3CD0& tA, Argument_1410F3CD0& tB);   // 0x00000001410F3CD0
};

struct Graph_141125E20
{
    char unk0x00[0x10];
    char tSelf[0xF8 - 0x10];                // 0x10
    Link_141125E20* pLinks;    // 0xF8
    unsigned long long nLinks; // 0x100
    char unk0x108[0x198 - 0x108];
    char tSection[0x28];                    // 0x198

    bool AddLink(const struct Message_1411267B0* pMessage, Event_1410F3CD0* pEvent);
};

Link_141125E20* sub_0000000141125E20(Graph_141125E20* pGraph, const Key_141125E20* pFrom, const Key_141125E20* pTo);   // 0x0000000141125E20

// Adds the message's link to the graph when it names both ends and the graph has no link between them yet, then tells
// the listeners. Returns whether it was added.
// 0x00000001411267B0
bool Graph_141125E20::AddLink(const Message_1411267B0* pMessage, Event_1410F3CD0* pEvent)
{
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)this->tSection);
    bool bAdded;
    if (pMessage->has_link())
    {
        Link_141125E20* pLink = pMessage->pLink;
        Message_1411267B0* pDefault = Message_1411267B0::default_instance_;
        if ((pLink ? *pLink : *pDefault->pLink).has_to() && (pLink ? *pLink : *pDefault->pLink).has_from())
        {
            if (sub_0000000141125E20(this, &pMessage->link().from().key(), &pMessage->link().to().key()) == this->pLinks + this->nLinks)
            {
                ((Vector_141127140*)&this->pLinks)->PushBack((const Entry_141127140&)(pLink ? *pLink : *pDefault->pLink));
                pEvent->Broadcast(*(Argument_1410F3CD0*)this->tSelf, *(Argument_1410F3CD0*)&pMessage->link());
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
