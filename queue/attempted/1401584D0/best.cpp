unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern char g_0000000141A87F18[]; // 0x0000000141A87F18
void* sub_000000014065E330();   // 0x000000014065E330

// Dispatches the message through the UI manager and frees its data.
inline void Send_1401584D0(Message* pMessage)
{
    if (g_0000000141EF6910)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, pMessage);
    }
    if (pMessage->data)
    {
        using Free = void (*)(void*, void*);
        auto a = reinterpret_cast<void***>(g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, pMessage->data);
    }
}

struct Result_1401584D0
{
    void* pFirst;
    void* pSecond;
};

template <int N>
struct Queue_1401584D0;

template <int N>
struct Iterator_1401584D0
{
    Queue_1401584D0<N>* pQueue;
    unsigned long long nIndex;
    Iterator_1401584D0(Queue_1401584D0<N>* pOwner, unsigned long long nPosition) : pQueue(pOwner), nIndex(nPosition) {}
};

template <int N>
struct ConstIterator_1401584D0
{
    Queue_1401584D0<N>* pQueue;
    unsigned long long nIndex;
    ConstIterator_1401584D0(const Iterator_1401584D0<N>& it) : pQueue(it.pQueue), nIndex(it.nIndex) {}
};

template <int N>
struct Queue_1401584D0
{
    unsigned long long nBegin;              // 0x00
    unsigned long long nEnd;                // 0x08
    Iterator_1401584D0<N> Begin() { return Iterator_1401584D0<N>(this, nBegin); }
    Iterator_1401584D0<N> End() { return Iterator_1401584D0<N>(this, nEnd); }
    Result_1401584D0 Erase(ConstIterator_1401584D0<N> itFirst, ConstIterator_1401584D0<N> itLast);
    void Clear() { Erase(End(), Begin()); }
};

template <>
Result_1401584D0 Queue_1401584D0<0>::Erase(ConstIterator_1401584D0<0> itFirst, ConstIterator_1401584D0<0> itLast);   // 0x0000000140662210
// iblis: differs the body takes this in rcx, a hidden result pointer in rdx and two iterators by address in r8 and r9
template <>
Result_1401584D0 Queue_1401584D0<1>::Erase(ConstIterator_1401584D0<1> itFirst, ConstIterator_1401584D0<1> itLast);   // 0x0000000140662520
// iblis: differs the body takes this in rcx, a hidden result pointer in rdx and two iterators by address in r8 and r9

struct Chat_1401584D0
{
    char aUnk00000[0xBC318];
    Queue_1401584D0<0> tWhispers;           // 0xBC318
    char aUnkBC328[0xBFA60 - 0xBC328];
    Queue_1401584D0<0> tMessages;           // 0xBFA60
    char aUnkBFA70[0xC31A8 - 0xBFA70];
    Queue_1401584D0<1> tNotices;            // 0xC31A8
};

// Clears the chat history queues and tells the chat list widget to clear its notifications.
// 0x00000001401584D0
void sub_00000001401584D0()
{
    Chat_1401584D0* pChat = (Chat_1401584D0*)sub_000000014065E330();
    pChat->tMessages.Clear();
    pChat->tNotices.Clear();
    pChat->tWhispers.Clear();
    auto action = sub_00000001400649B0("learChatNotifications", 0xaf63fe4c86022652ull);
    auto target = sub_00000001400649B0("hatListWidgetMessage", 0xaf63fe4c86022652ull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    Send_1401584D0(&m);
}
