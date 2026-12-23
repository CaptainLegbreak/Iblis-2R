// iblis: std:c++17
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* pSection);

struct Message_0000000141229E60;

struct Vector_00000001410F9520
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    void Reserve(unsigned long long nRequired);   // 0x00000001410F9520
};
struct Event_1410E81C0
{
    void Broadcast();                       // 0x00000001410E81C0
};

struct List_1410F9450
{
    char pad00[0x18];
    Message_0000000141229E60** ppElements;  // 0x18
    int nCount;                             // 0x20
};
struct Deletable_000000014122BDE0;
struct Response_1410F9450
{
    char pad00[0x18];
    List_1410F9450* pList;                  // 0x18

};
extern Deletable_000000014122BDE0* SubscribeResponse_default_instance_;   // 0x0000000141E0FFE0

static __forceinline const List_1410F9450& GetList(const Response_1410F9450& t) { return t.pList ? *t.pList : *((const Response_1410F9450*)SubscribeResponse_default_instance_)->pList; }

struct Iter
{
    Message_0000000141229E60** p;
    Iter(Message_0000000141229E60** q) : p(q) {}
    Iter& operator++() { ++p; return *this; }
    bool operator==(const Iter& o) const { return p == o.p; }
    bool operator!=(const Iter& o) const { return p != o.p; }
    Message_0000000141229E60* operator*() const { return *p; }
};
static __forceinline Iter Begin(const List_1410F9450& t) { return Iter(t.ppElements); }
static __forceinline Iter End(const List_1410F9450& t) { return Iter(t.ppElements + t.nCount); }
struct Range { const List_1410F9450& t; Range(const List_1410F9450& r) : t(r) {} Iter begin() const { return Begin(t); } Iter end() const { return End(t); } };
template <class F> static __forceinline void Each(Message_0000000141229E60** p, Message_0000000141229E60** e, F f) { for (; p != e; ++p) f(**p); }

struct Lock_1410F9450
{
    void* const pSection;
    __forceinline Lock_1410F9450(void* p) : pSection(p) { EnterCriticalSection(p); }
    __forceinline ~Lock_1410F9450() { LeaveCriticalSection(pSection); }
};

struct Owner_1410F8E40
{
    char pad00[0x70];
    bool bLoaded;                           // 0x70
    char pad71[7];
    Vector_00000001410F9520 tMessages;      // 0x78
    long long tSection[5];                  // 0x90
    char padB8[0x158 - 0xB8];
    Event_1410E81C0 tLoaded;                // 0x158

    void Add(const Message_0000000141229E60& tMessage);   // 0x00000001410F8E40
    void OnLoaded(const int& nError, const Response_1410F9450& tResponse);
};

// Takes the list from a successful response, under the lock, and tells the listeners.
// 0x00000001410F9450
void Owner_1410F8E40::OnLoaded(const int& nError, const Response_1410F9450& tResponse)
{
    if (nError != 0)
        return;
    bLoaded = true;
    {
        Lock_1410F9450 tLock(tSection);
        tMessages.Reserve(GetList(tResponse).nCount);
        for (Message_0000000141229E60* p : Range(GetList(tResponse)))
            Add(*p);
    }
    tLoaded.Broadcast();
}
