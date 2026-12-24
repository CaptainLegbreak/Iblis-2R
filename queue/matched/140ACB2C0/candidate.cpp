extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
typedef void (*FreeFunc)(void*);
extern FreeFunc gpfn_00000001418A86E8; // 0x00000001418A86E8
struct HashMap_140ACC4F0;
struct Node_140ACB2C0
{
    void* data;
    Node_140ACB2C0* next;
};
struct Entry_140ACC4F0
{
    unsigned key;
    char gap[4];
    Node_140ACB2C0* pList;
    int nUses;
    bool bKeep;
};
Entry_140ACC4F0* sub_0000000140ACC4F0(HashMap_140ACC4F0*, const unsigned*); // 0x0000000140ACC4F0
void sub_0000000140ACC390(HashMap_140ACC4F0*, const unsigned*);             // 0x0000000140ACC390
struct Owner_140ACB2C0
{
    char unknown[0x18];
    void* lock;
    char gap[0xF0];
    void Remove(const unsigned*);
};
struct LockGuard_140ACB2C0
{
    void* lock;
    LockGuard_140ACB2C0(void* p)
        : lock(p)
    {
        AcquireSRWLockExclusive(lock);
    }
    ~LockGuard_140ACB2C0()
    {
        ReleaseSRWLockExclusive(lock);
    }
};
// Inferred locked cache removal: free unused linked data or mark referenced entry inactive.
// 0x0000000140ACB2C0
void Owner_140ACB2C0::Remove(const unsigned* key)
{
    auto self = this;
    auto lock = &self->lock;
    LockGuard_140ACB2C0 guard(lock);
    auto map = (HashMap_140ACC4F0*)((char*)self + 0x110);
    auto entry = sub_0000000140ACC4F0(map, key);
    if (entry)
    {
        if (!entry->nUses)
        {
            auto node = entry->pList;
            while (node)
            {
                auto next = node->next;
                gpfn_00000001418A86E8(node->data);
                node->data = nullptr;
                gpfn_00000001418A86E8(node);
                node = next;
            }
            sub_0000000140ACC390(map, key);
        }
        else
            entry->bKeep = false;
    }
}
