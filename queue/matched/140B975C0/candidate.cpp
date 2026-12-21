// curl's Curl_mk_dnscache: Curl_hash_init(hash, 7, Curl_hash_str, Curl_str_key_compare, freednsentry), with
// Curl_hash_init and Curl_llist_init inlined.
typedef unsigned long long size_t;
typedef void* (*AllocFunc_140B975C0)(size_t nSize);
extern AllocFunc_140B975C0 gpfn_0000000141998558;   // 0x0000000141998558

struct sub_0000000140B97570_List;
struct Callbacks_140B93B90;
struct Node_140B93B90;
size_t sub_0000000140B93E60(const char* s, size_t len, size_t buckets);   // 0x0000000140B93E60
int sub_0000000140B93E90(const void* a, size_t alen, const void* b, size_t blen);   // 0x0000000140B93E90
void sub_0000000140B97570(sub_0000000140B97570_List* pList);   // 0x0000000140B97570
void sub_0000000140B93B90(Callbacks_140B93B90* pCallbacks, Node_140B93B90* pNode);   // 0x0000000140B93B90

typedef void (*Curl_llist_dtor)(void*, void*);
typedef size_t (*hash_function)(void* key, size_t key_length, size_t slots_num);
typedef size_t (*comp_function)(void* key1, size_t key1_len, void* key2, size_t key2_len);
typedef void (*Curl_hash_dtor)(void*);

struct Curl_llist
{
    void* head;
    void* tail;
    Curl_llist_dtor dtor;
    size_t size;
};

struct Curl_hash
{
    Curl_llist* table;
    hash_function hash_func;
    comp_function comp_func;
    Curl_hash_dtor dtor;
    int slots;
    size_t size;
};

static inline void Curl_llist_init(Curl_llist* l, Curl_llist_dtor dtor)
{
    l->size = 0;
    l->dtor = dtor;
    l->head = nullptr;
    l->tail = nullptr;
}

static inline int Curl_hash_init(Curl_hash* h, int slots, hash_function hfunc, comp_function comparator, Curl_hash_dtor dtor)
{
    int i;

    if (!slots || !hfunc || !comparator || !dtor)
        return 1; /* failure */

    h->hash_func = hfunc;
    h->comp_func = comparator;
    h->dtor = dtor;
    h->size = 0;
    h->slots = slots;

    h->table = (Curl_llist*)gpfn_0000000141998558(slots * sizeof(Curl_llist));
    if (h->table)
    {
        for (i = 0; i < slots; ++i)
            Curl_llist_init(&h->table[i], (Curl_llist_dtor)sub_0000000140B93B90);
        return 0; /* fine */
    }
    h->slots = 0;
    return 1; /* failure */
}

// 0x0000000140B975C0
int sub_0000000140B975C0(Curl_hash* hash)
{
    return Curl_hash_init(hash, 7, (hash_function)sub_0000000140B93E60, (comp_function)sub_0000000140B93E90, (Curl_hash_dtor)sub_0000000140B97570);
}
