unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern char g_0000000141998D18[]; // 0x0000000141998D18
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
        using Free = void (*)(void*, void*);
        auto a = reinterpret_cast<void***>(g_0000000141998D18);
        reinterpret_cast<Free>((*a)[4])(a, pMessage->data);
    }
}

struct Result_14012D490
{
    void* pFirst;
    void* pSecond;
};

template <int N>
struct Queue_14012D490;

template <int N>
struct Iterator_14012D490
{
    Queue_14012D490<N>* pQueue;
    unsigned long long nIndex;
    Iterator_14012D490(Queue_14012D490<N>* pOwner, unsigned long long nPosition) : pQueue(pOwner), nIndex(nPosition) {}
};

template <int N>
struct ConstIterator_14012D490
{
    Queue_14012D490<N>* pQueue;
    unsigned long long nIndex;
    ConstIterator_14012D490(const Iterator_14012D490<N>& it) : pQueue(it.pQueue), nIndex(it.nIndex) {}
};

template <int N>
struct Queue_14012D490
{
    unsigned long long nBegin;              // 0x00
    unsigned long long nEnd;                // 0x08
    Iterator_14012D490<N> Begin() { return Iterator_14012D490<N>(this, nBegin); }
    Iterator_14012D490<N> End() { return Iterator_14012D490<N>(this, nEnd); }
    Result_14012D490 Erase(ConstIterator_14012D490<N> itFirst, ConstIterator_14012D490<N> itLast);
    void Clear() { Erase(End(), Begin()); }
};

template <>
Result_14012D490 Queue_14012D490<0>::Erase(ConstIterator_14012D490<0> itFirst, ConstIterator_14012D490<0> itLast);   // 0x00000001405F28D0
// iblis: differs the body takes this in rcx, a hidden result pointer in rdx and two iterators by address in r8 and r9
template <>
Result_14012D490 Queue_14012D490<1>::Erase(ConstIterator_14012D490<1> itFirst, ConstIterator_14012D490<1> itLast);   // 0x00000001405F2BE0
// iblis: differs the body takes this in rcx, a hidden result pointer in rdx and two iterators by address in r8 and r9

struct Chat_14012D490
{
    char aUnk00000[0xBC318];
    Queue_14012D490<0> tWhispers;           // 0xBC318
    char aUnkBC328[0xBFA60 - 0xBC328];
    Queue_14012D490<0> tMessages;           // 0xBFA60
    char aUnkBFA70[0xC31A8 - 0xBFA70];
    Queue_14012D490<1> tNotices;            // 0xC31A8
};

// Clears the chat history queues and tells the chat list widget to clear its notifications.
// 0x000000014012D490
void sub_000000014012D490()
{
    Chat_14012D490* pChat = (Chat_14012D490*)sub_00000001405EE970();
    pChat->tMessages.Clear();
    pChat->tNotices.Clear();
    pChat->tWhispers.Clear();
    auto action = sub_000000014005FAB0("learChatNotifications", 0xaf63fe4c86022652ull);
    auto target = sub_000000014005FAB0("hatListWidgetMessage", 0xaf63fe4c86022652ull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    Send_14012D490(&m);
}
