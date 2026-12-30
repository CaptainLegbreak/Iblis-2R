// Curl_multi_handle of libcurl 7.75.0, lib/multi.c (curl licence, Copyright Daniel Stenberg and contributors), with the members of
// its structures that the function needs and sh_init, Curl_hash_init (lib/hash.c), Curl_llist_init and Curl_llist_destroy
// (lib/llist.c), curlx_nonblock (lib/nonblock.c) and Curl_conncache_destroy (lib/conncache.c) as they were inlined.
typedef unsigned long long size_t;
typedef unsigned long long curl_socket_t;
#define CURL_SOCKET_BAD (~(curl_socket_t)0)
#define CURL_MULTI_HANDLE 0x000bab1e
#define FIONBIO 0x8004667e
#define CURLPIPE_MULTIPLEX 1

extern "C" __declspec(dllimport) int __stdcall ioctlsocket(curl_socket_t s, long cmd, unsigned long* argp);
extern "C" __declspec(dllimport) int __stdcall closesocket(curl_socket_t s);

struct curl_llist_element;
struct curl_llist
{
    curl_llist_element* head;               // 0x00
    curl_llist_element* tail;               // 0x08
    void (*dtor)(void* user, void* elem);   // 0x10
    size_t size;                            // 0x18
};
struct curl_hash
{
    curl_llist* table;                      // 0x00
    void* hash_func;                        // 0x08
    void* comp_func;                        // 0x10
    void* dtor;                             // 0x18
    int slots;                              // 0x20
    size_t size;                            // 0x28
};
struct conncache
{
    curl_hash hash;                         // 0x00
    char pad30[0x28];
};
struct Curl_multi
{
    int magic;                              // 0x000
    char pad004[0x1C];
    curl_llist msglist;                     // 0x020
    curl_llist pending;                     // 0x040
    char pad060[0x20];
    curl_hash hostcache;                    // 0x080
    char pad0B0[8];
    curl_hash sockhash;                     // 0x0B8
    conncache conn_cache;                   // 0x0E8
    long maxconnects;                       // 0x140
    char pad144[0x2C];
    unsigned int max_concurrent_streams;    // 0x170
    curl_socket_t wakeup_pair[2];           // 0x178
    bool multiplexing;                      // 0x188
    char pad189[2];
    bool ipv6_works;                        // 0x18B
    char pad18C[4];
};
static_assert(sizeof(Curl_multi) == 0x190, "size");

typedef void* (*curl_malloc_callback)(size_t);
typedef void* (*curl_calloc_callback)(size_t, size_t);
typedef void (*curl_free_callback)(void*);
extern curl_malloc_callback gpfn_00000001418A8548;      // 0x00000001418A8548
extern curl_calloc_callback g_00000001418A92D8;         // 0x00000001418A92D8
extern curl_free_callback gpfn_00000001418A86E8;        // 0x00000001418A86E8

unsigned long long sub_0000000140AFC620(unsigned long long* pKey, void* pUnused, unsigned long long nBuckets);   // 0x0000000140AFC620
int sub_0000000140AFC630(long long* pLeft, void* pUnused, long long* pRight);   // 0x0000000140AFC630
void sub_0000000140AFC890();   // 0x0000000140AFC890
struct Callbacks_140B19C20;
struct Node_140B19C20;
void sub_0000000140B19C20(Callbacks_140B19C20* pCallbacks, Node_140B19C20* pNode);   // 0x0000000140B19C20
#define hash_fd sub_0000000140AFC620
#define fd_key_compare sub_0000000140AFC630
#define sh_freeentry sub_0000000140AFC890
#define hash_element_dtor sub_0000000140B19C20

// Curl_mk_dnscache
int sub_0000000140B1D650(curl_hash* hash);   // 0x0000000140B1D650
// Curl_conncache_init
int sub_0000000140B15080(conncache* connc, int size);   // 0x0000000140B15080
// Curl_socketpair
int sub_0000000140B25060(int domain, int type, int protocol, curl_socket_t* socks);   // 0x0000000140B25060
// Curl_hash_destroy
void sub_0000000140B19E60(curl_hash* h);   // 0x0000000140B19E60
// Curl_llist_remove
void sub_0000000140B19870(curl_llist* list, curl_llist_element* e, void* user);   // 0x0000000140B19870

static __forceinline void Curl_llist_init(curl_llist* l, void (*dtor)(void*, void*))
{
    l->size = 0;
    l->dtor = dtor;
    l->head = nullptr;
    l->tail = nullptr;
}
static __forceinline void Curl_llist_destroy(curl_llist* list, void* user)
{
    if (list)
    {
        while (list->size > 0)
            sub_0000000140B19870(list, list->tail, user);
    }
}
// return 1 on error, 0 is fine
static __forceinline int Curl_hash_init(curl_hash* h, int slots, void* hfunc, void* comparator, void* dtor)
{
    int i;

    if (!slots || !hfunc || !comparator || !dtor)
        return 1;   // failure

    h->hash_func = hfunc;
    h->comp_func = comparator;
    h->dtor = dtor;
    h->size = 0;
    h->slots = slots;

    h->table = static_cast<curl_llist*>(gpfn_00000001418A8548(slots * sizeof(curl_llist)));
    if (h->table)
    {
        for (i = 0; i < slots; ++i)
            Curl_llist_init(&h->table[i], (void (*)(void*, void*))hash_element_dtor);
        return 0;   // fine
    }
    h->slots = 0;
    return 1;       // failure
}
static __forceinline int sh_init(curl_hash* hash, int hashsize)
{
    return Curl_hash_init(hash, hashsize, (void*)hash_fd, (void*)fd_key_compare, (void*)sh_freeentry);
}
static __forceinline int curlx_nonblock(curl_socket_t sockfd, int nonblock)
{
    unsigned long flags = nonblock ? 1UL : 0UL;
    return ioctlsocket(sockfd, FIONBIO, &flags);
}
static __forceinline void Curl_conncache_destroy(conncache* connc)
{
    if (connc)
        sub_0000000140B19E60(&connc->hash);
}

// 0x0000000140AFC8A0
Curl_multi* sub_0000000140AFC8A0(int hashsize, int chashsize)
{
    Curl_multi* multi = static_cast<Curl_multi*>(g_00000001418A92D8(1, sizeof(Curl_multi)));

    if (!multi)
        return nullptr;

    multi->magic = CURL_MULTI_HANDLE;

    if (sub_0000000140B1D650(&multi->hostcache))
        goto error;

    if (sh_init(&multi->sockhash, 911))     // hashsize, which is this in every caller
        goto error;

    if (sub_0000000140B15080(&multi->conn_cache, chashsize))
        goto error;

    Curl_llist_init(&multi->msglist, nullptr);
    Curl_llist_init(&multi->pending, nullptr);

    multi->multiplexing = true;

    // -1 means it not set by user, use the default value
    multi->maxconnects = -1;
    multi->max_concurrent_streams = 100;
    multi->ipv6_works = false;

    if (sub_0000000140B25060(1, 1, 0, multi->wakeup_pair) < 0)
    {
        multi->wakeup_pair[0] = CURL_SOCKET_BAD;
        multi->wakeup_pair[1] = CURL_SOCKET_BAD;
    }
    else if (curlx_nonblock(multi->wakeup_pair[0], 1) < 0 || curlx_nonblock(multi->wakeup_pair[1], 1) < 0)
    {
        closesocket(multi->wakeup_pair[0]);
        closesocket(multi->wakeup_pair[1]);
        multi->wakeup_pair[0] = CURL_SOCKET_BAD;
        multi->wakeup_pair[1] = CURL_SOCKET_BAD;
    }

    return multi;

error:
    sub_0000000140B19E60(&multi->sockhash);
    sub_0000000140B19E60(&multi->hostcache);
    Curl_conncache_destroy(&multi->conn_cache);
    Curl_llist_destroy(&multi->msglist, nullptr);
    Curl_llist_destroy(&multi->pending, nullptr);

    gpfn_00000001418A86E8(multi);
    return nullptr;
}
