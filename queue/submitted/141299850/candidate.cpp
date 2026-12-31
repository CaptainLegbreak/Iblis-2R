// iblis: std:c++17
#include <atomic>

struct Key_1400845E0 { const char* data; unsigned long long size; };

struct State_141299850
{
    char aPad00[8];
    std::atomic<int> nUses;                 // 0x08  the game changes it with lock xadd at 0x140488214
};
struct Node_141299850
{
    void* pNext;                            // 0x00
    char aKey[0x28];                        // 0x08
    void* pObject;                          // 0x30
    State_141299850* pRep;                  // 0x38
};
struct Iterator_1400845E0
{
    void* node;
    void** bucket;
    void** end;
    Iterator_1400845E0(void* n, void** b, void** e) : node(n), bucket(b), end(e) {}
};
struct Map_1400845E0
{
    unsigned long long capacity;
    void** buckets;
    unsigned long long count;
    float fMaxLoad;
    Iterator_1400845E0 Find(const Key_1400845E0& key) const;   // 0x00000001400845E0
};

struct SharedPtr_1404881F0;
void sub_00000001404881F0(SharedPtr_1404881F0* pPart);   // 0x00000001404881F0
struct Map_14129E7D0;
struct String_140C2E2D0;
int sub_000000014129E7D0(Map_14129E7D0* pMap, const String_140C2E2D0* pKey);   // 0x000000014129E7D0

struct Part_141299850
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08
};

struct Scope_141299850
{
    char aPad00[0x68];
    Part_141299850* pParts;                 // 0x68
    unsigned long long nParts;              // 0x70
    char aPad78[8];
    Map_1400845E0 tNames;                   // 0x80
};

struct Name_141299850
{
    void* p00;                              // 0x00
    Key_1400845E0 tKey;                     // 0x08
};

// std::deque<Scope*> with 8 elements a block.
struct Deque_141299850
{
    static constexpr int kBlock = 8;
    void* pProxy;                           // 0x00
    Scope_141299850*** pppMap;              // 0x08
    unsigned long long nMapSize;            // 0x10
    unsigned long long nOffset;             // 0x18
    unsigned long long nSize;               // 0x20

    struct Iterator
    {
        Deque_141299850* pDeque;
        unsigned long long nAt;

        Iterator(unsigned long long n, Deque_141299850* p) : pDeque(p), nAt(n) {}
        Scope_141299850*& operator*() const
        {
            return pDeque->pppMap[pDeque->GetBlock(nAt)][nAt % 8];

        }
        Iterator& operator--() { --nAt; return *this; }
    };
    __forceinline unsigned long long GetBlock(unsigned long long n) const { return (n >> 3) & (nMapSize - 1); }
    bool empty() const { return nSize == 0; }
    Iterator end() { return Iterator(nOffset + nSize, this); }
    static Iterator Previous(Iterator t) { return --t; }
    Scope_141299850*& back() { return *--end(); }
};

struct Owner_141299850
{
    char aPad00[0x10];
    Deque_141299850 tScopes;                // 0x10

    void Forget(Name_141299850** ppName);
};

// Drops a name's part from the innermost scope when nobody else holds it.
// 0x0000000141299850
void Owner_141299850::Forget(Name_141299850** ppName)
{
    if (tScopes.empty())
        return;
    Scope_141299850* pScope = tScopes.back();
    if (!*ppName)
        return;
    Iterator_1400845E0 it = pScope->tNames.Find((*ppName)->tKey);
    Node_141299850* pNode = (Node_141299850*)it.node;
    if (pNode && pNode->pRep && pNode->pRep->nUses.load(std::memory_order_acquire) == 1)
    {
        for (Part_141299850* p = pScope->pParts, *pEnd = p + pScope->nParts; p != pEnd; ++p)
        {
            if (p->pObject == pNode->pObject)
            {
                sub_00000001404881F0((SharedPtr_1404881F0*)p);
                break;
            }
        }
        sub_000000014129E7D0((Map_14129E7D0*)&pScope->tNames, (const String_140C2E2D0*)&(*ppName)->tKey);
    }
}
