extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
typedef void (*FreeFunc)(void*);
extern FreeFunc gpfn_0000000141997548; // 0x0000000141997548
struct HashMap_140B464B0;
struct Node_140B45280
{
    void* data;
    Node_140B45280* next;
};
struct Entry_140B464B0
{
    unsigned key;
    char gap[4];
    Node_140B45280* pList;
    int nUses;
    bool bKeep;
};
Entry_140B464B0* sub_0000000140B464B0(HashMap_140B464B0*, const unsigned*); // 0x0000000140B464B0
void sub_0000000140B46350(HashMap_140B464B0*, const unsigned*);             // 0x0000000140B46350
struct Owner_140B45280
{
    char unknown[0x18];
    void* lock;
    char gap[0xF0];
    void Remove(const unsigned*);
};
struct LockGuard_140B45280
{
    void* lock;
    LockGuard_140B45280(void* p)
        : lock(p)
    {
        AcquireSRWLockExclusive(lock);
    }
    ~LockGuard_140B45280()
    {
        ReleaseSRWLockExclusive(lock);
    }
};
// Inferred locked cache removal: free unused linked data or mark referenced entry inactive.
// 0x0000000140B45280
void Owner_140B45280::Remove(const unsigned* key)
{
    auto self = this;
    auto lock = &self->lock;
    LockGuard_140B45280 guard(lock);
    auto map = (HashMap_140B464B0*)((char*)self + 0x110);
    auto entry = sub_0000000140B464B0(map, key);
    if (entry)
    {
        if (!entry->nUses)
        {
            auto node = entry->pList;
            while (node)
            {
                auto next = node->next;
                gpfn_0000000141997548(node->data);
                node->data = nullptr;
                gpfn_0000000141997548(node);
                node = next;
            }
            sub_0000000140B46350(map, key);
        }
        else
            entry->bKeep = false;
    }
}
