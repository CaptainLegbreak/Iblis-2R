// libcurl's Curl_hash_destroy: empties every slot's list (removing from the tail, with the hash as user data), frees
// the slot table through curl's free callback and resets the hash.
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Curl_llist_0000000140B93DD0
{
    void* head;                             // 0x00
    void* tail;                             // 0x08
    void* dtor;                             // 0x10
    unsigned long long size;                // 0x18
};

struct Curl_hash_0000000140B93DD0
{
    Curl_llist_0000000140B93DD0* table;     // 0x00
    void* hash_func;                        // 0x08
    void* comp_func;                        // 0x10
    void* dtor;                             // 0x18
    int slots;                              // 0x20
    unsigned long long size;                // 0x28
};

void sub_0000000140B937E0(void* pRegistry, void* pHandle, void* pUser);   // 0x0000000140B937E0
// iblis: differs the third argument is libcurl's user pointer (Curl_llist_remove), not an int

static inline void Curl_llist_destroy_0000000140B93DD0(Curl_llist_0000000140B93DD0* list, void* user)
{
    if (list)
    {
        while (list->size > 0)
            sub_0000000140B937E0(list, list->tail, user);
    }
}

// 0x0000000140B93DD0
void sub_0000000140B93DD0(Curl_hash_0000000140B93DD0* h)
{
    for (int i = 0; i < h->slots; ++i)
        Curl_llist_destroy_0000000140B93DD0(&h->table[i], h);
    gpfn_0000000141997548(h->table);
    h->table = 0;
    h->size = 0;
    h->slots = 0;
}
