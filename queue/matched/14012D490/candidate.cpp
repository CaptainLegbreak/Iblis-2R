// iblis: std:c++17
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void* sub_00000001405EE970();   // 0x00000001405EE970

// Dispatches the message through the UI manager and frees its data.
inline void Send_14012D490(Message* pMessage)
{
    if (g_0000000141E076A8)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, pMessage);
    }
    if (pMessage->data)
    {
        IAllocator_0000000141527E90* const pAllocator = &g_0000000141998D18;
        pAllocator->Free(pMessage->data);
    }
}

struct Result_14012D490
{
    void* pFirst;
    void* pSecond;
};

struct QueueMessage_14012D490;
struct IteratorMessage_14012D490
{
    QueueMessage_14012D490* pQueue;
    unsigned long long nIndex;
    IteratorMessage_14012D490(QueueMessage_14012D490* pOwner, unsigned long long nPosition) : pQueue(pOwner), nIndex(nPosition) {}
};
struct ConstIteratorMessage_14012D490
{
    QueueMessage_14012D490* pQueue;
    unsigned long long nIndex;
    ConstIteratorMessage_14012D490(const IteratorMessage_14012D490& it) : pQueue(it.pQueue), nIndex(it.nIndex) {}
};
struct QueueMessage_14012D490
{
    unsigned long long nBegin;              // 0x00
    unsigned long long nEnd;                // 0x08
    IteratorMessage_14012D490 Begin() { return IteratorMessage_14012D490(this, nBegin); }
    IteratorMessage_14012D490 End() { return IteratorMessage_14012D490(this, nEnd); }
    Result_14012D490 Erase(ConstIteratorMessage_14012D490 itFirst, ConstIteratorMessage_14012D490 itLast);   // 0x00000001405F28D0
    // iblis: differs the body takes this in rcx, a hidden result pointer in rdx and two iterators by address in r8 and r9
    void Clear() { Erase(Begin(), End()); }
};

struct QueueNotice_14012D490;
struct IteratorNotice_14012D490
{
    QueueNotice_14012D490* pQueue;
    unsigned long long nIndex;
    IteratorNotice_14012D490(QueueNotice_14012D490* pOwner, unsigned long long nPosition) : pQueue(pOwner), nIndex(nPosition) {}
};
struct ConstIteratorNotice_14012D490
{
    QueueNotice_14012D490* pQueue;
    unsigned long long nIndex;
    ConstIteratorNotice_14012D490(const IteratorNotice_14012D490& it) : pQueue(it.pQueue), nIndex(it.nIndex) {}
};
struct QueueNotice_14012D490
{
    unsigned long long nBegin;              // 0x00
    unsigned long long nEnd;                // 0x08
    IteratorNotice_14012D490 Begin() { return IteratorNotice_14012D490(this, nBegin); }
    IteratorNotice_14012D490 End() { return IteratorNotice_14012D490(this, nEnd); }
    Result_14012D490 Erase(ConstIteratorNotice_14012D490 itFirst, ConstIteratorNotice_14012D490 itLast);   // 0x00000001405F2BE0
    // iblis: differs the body takes this in rcx, a hidden result pointer in rdx and two iterators by address in r8 and r9
    void Clear() { Erase(Begin(), End()); }
};

struct Chat_14012D490
{
    char aUnk00000[0xBC318];
    QueueMessage_14012D490 tWhispers;           // 0xBC318
    char aUnkBC328[0xBFA60 - 0xBC328];
    QueueMessage_14012D490 tMessages;           // 0xBFA60
    char aUnkBFA70[0xC31A8 - 0xBFA70];
    QueueNotice_14012D490 tNotices;            // 0xC31A8
};

// Tells the chat list widget to clear its notifications.
inline void TellChatList_14012D490()
{
    auto action = sub_000000014005FAB0("learChatNotifications", 0xaf63fe4c86022652ull);
    auto target = sub_000000014005FAB0("hatListWidgetMessage", 0xaf63fe4c86022652ull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    Send_14012D490(&m);
}
// Clears the chat history queues and tells the chat list widget to clear its notifications.
// 0x000000014012D490
void sub_000000014012D490()
{
    Chat_14012D490* pChat = (Chat_14012D490*)sub_00000001405EE970();
    pChat->tMessages.Clear();
    pChat->tNotices.Clear();
    pChat->tWhispers.Clear();
    TellChatList_14012D490();

}
