// iblis: std:c++17
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* pSection);

struct Message_00000001411A55F0;

struct Vector_0000000141075180
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    void Reserve(unsigned long long nRequired);   // 0x0000000141075180
};
struct Event_141063EF0
{
    void Broadcast();                       // 0x0000000141063EF0
};

struct List_1410750B0
{
    char pad00[0x18];
    Message_00000001411A55F0** ppElements;  // 0x18
    int nCount;                             // 0x20
};
struct Deletable_00000001411A7570;
struct Response_1410750B0
{
    char pad00[0x18];
    List_1410750B0* pList;                  // 0x18

};
extern Deletable_00000001411A7570* SubscribeResponse_default_instance_;   // 0x0000000141D20DE8

static __forceinline const List_1410750B0& GetList(const Response_1410750B0& t) { return t.pList ? *t.pList : *((const Response_1410750B0*)SubscribeResponse_default_instance_)->pList; }

struct Iter
{
    Message_00000001411A55F0** p;
    Iter(Message_00000001411A55F0** q) : p(q) {}
    Iter& operator++() { ++p; return *this; }
    bool operator==(const Iter& o) const { return p == o.p; }
    bool operator!=(const Iter& o) const { return p != o.p; }
    Message_00000001411A55F0* operator*() const { return *p; }
};
static __forceinline Iter Begin(const List_1410750B0& t) { return Iter(t.ppElements); }
static __forceinline Iter End(const List_1410750B0& t) { return Iter(t.ppElements + t.nCount); }
struct Range { const List_1410750B0& t; Range(const List_1410750B0& r) : t(r) {} Iter begin() const { return Begin(t); } Iter end() const { return End(t); } };
template <class F> static __forceinline void Each(Message_00000001411A55F0** p, Message_00000001411A55F0** e, F f) { for (; p != e; ++p) f(**p); }

struct Lock_1410750B0
{
    void* const pSection;
    __forceinline Lock_1410750B0(void* p) : pSection(p) { EnterCriticalSection(p); }
    __forceinline ~Lock_1410750B0() { LeaveCriticalSection(pSection); }
};

struct Owner_141074AA0
{
    char pad00[0x70];
    bool bLoaded;                           // 0x70
    char pad71[7];
    Vector_0000000141075180 tMessages;      // 0x78
    long long tSection[5];                  // 0x90
    char padB8[0x158 - 0xB8];
    Event_141063EF0 tLoaded;                // 0x158

    void Add(const Message_00000001411A55F0& tMessage);   // 0x0000000141074AA0
    void OnLoaded(const int& nError, const Response_1410750B0& tResponse);
};

// Takes the list from a successful response, under the lock, and tells the listeners.
// 0x00000001410750B0
void Owner_141074AA0::OnLoaded(const int& nError, const Response_1410750B0& tResponse)
{
    if (nError != 0)
        return;
    bLoaded = true;
    {
        Lock_1410750B0 tLock(tSection);
        tMessages.Reserve(GetList(tResponse).nCount);
        for (Message_00000001411A55F0* p : Range(GetList(tResponse)))
            Add(*p);
    }
    tLoaded.Broadcast();
}
