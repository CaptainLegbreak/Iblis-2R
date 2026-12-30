// curl_multi_add_handle of libcurl 7.75.0, lib/multi.c (curl licence, Copyright Daniel Stenberg and contributors), with the
// members of its structures that the function needs and Curl_llist_init, multistate and the share locks as they were inlined.
extern "C" void* __cdecl memset(void* p, int n, unsigned long long nSize);
#pragma intrinsic(memset)

typedef int CURLMcode;
#define CURLM_OK 0
#define CURLM_BAD_HANDLE 1
#define CURLM_BAD_EASY_HANDLE 2
#define CURLM_ADDED_ALREADY 7
#define CURLM_RECURSIVE_API_CALL 8
#define CURL_MULTI_HANDLE 0x000bab1e
#define CURLEASY_MAGIC_NUMBER 0xc0dedbadU
#define CURL_LOCK_DATA_CONNECT 5
#define CURL_LOCK_ACCESS_SINGLE 2
#define EXPIRE_RUN_NOW 8

struct Curl_easy;
struct curltime
{
    long long tv_sec;
    int tv_usec;
};
struct curl_llist
{
    void* head;
    void* tail;
    void (*dtor)(void*, void*);
    unsigned long long size;
};
struct conncache
{
    char pad00[0x50];
    Curl_easy* closure_handle;              // 0x50
};
typedef void (*curl_lock_function)(Curl_easy* handle, int data, int locktype, void* userptr);
typedef void (*curl_unlock_function)(Curl_easy* handle, int data, void* userptr);
struct Curl_share
{
    unsigned int magic;                     // 0x00
    unsigned int specifier;                 // 0x04
    char pad08[8];
    curl_lock_function lockfunc;            // 0x10
    curl_unlock_function unlockfunc;        // 0x18
    void* clientdata;                       // 0x20
    conncache conn_cache;                   // 0x28
};
struct Curl_multi
{
    int magic;                              // 0x000
    Curl_easy* easyp;                       // 0x008
    Curl_easy* easylp;                      // 0x010
    int num_easy;                           // 0x018
    int num_alive;                          // 0x01C
    char pad020[0x60];
    char hostcache[0x68];                   // 0x080
    conncache conn_cache;                   // 0x0E8
    char pad140[0x20];
    curltime timer_lastcall;                // 0x160
    char pad170[0x1A];
    bool in_callback;                       // 0x18A
};
struct Curl_easy
{
    unsigned int magic;                     // 0x000
    Curl_easy* next;                        // 0x008
    Curl_easy* prev;                        // 0x010
    char pad018[0x38];
    int mstate;                             // 0x050
    char pad054[0x74];
    void* dns_hostcache;                    // 0x0C8
    int dns_hostcachetype;                  // 0x0D0
    Curl_multi* multi;                      // 0x0D8
    char pad0E0[8];
    Curl_share* share;                      // 0x0E8
    char pad0F0[0xF8];
    char* set_errorbuffer;                  // 0x1E8
    char pad1F0[0x108];
    int set_timeout;                        // 0x2F8
    char pad2FC[0xC];
    int set_server_response_timeout;        // 0x308
    char pad30C[0x7D9];
    bool set_no_signal;                     // 0xAE5
    char padAE6[0x1DA];
    conncache* state_conn_cache;            // 0xCC0
    char padCC8[0x18];
    int state_lastconnect_id;               // 0xCE0
    char padCE4[0x1CC];
    curl_llist state_timeoutlist;           // 0xEB0
};

// Curl_expire
void sub_0000000140B00530(Curl_easy* data, long long milli, int id);   // 0x0000000140B00530
// iblis: differs this is the library's own prototype
// Curl_update_timer
CURLMcode sub_0000000140B00490(Curl_multi* multi);   // 0x0000000140B00490
// iblis: differs this is the library's own prototype

static __forceinline void Curl_llist_init(curl_llist* l, void (*dtor)(void*, void*))
{
    l->size = 0;
    l->dtor = dtor;
    l->head = nullptr;
    l->tail = nullptr;
}
static __forceinline void multistate(Curl_easy* data, int state)
{
    if (data->mstate == state)
        return;     // don't bother when the new state is the same as the old state
    data->mstate = state;
}
static __forceinline int Curl_share_lock(Curl_easy* data, int type, int accesstype)
{
    Curl_share* share = data->share;
    if (!share)
        return 4;
    if (share->specifier & (1 << type))
    {
        if (share->lockfunc)    // only call this if set!
            share->lockfunc(data, type, accesstype, share->clientdata);
    }
    return 0;
}
static __forceinline int Curl_share_unlock(Curl_easy* data, int type)
{
    Curl_share* share = data->share;
    if (!share)
        return 4;
    if (share->specifier & (1 << type))
    {
        if (share->unlockfunc)  // only call this if set!
            share->unlockfunc(data, type, share->clientdata);
    }
    return 0;
}
#define CONNCACHE_LOCK(x) if ((x)->share) Curl_share_lock(x, CURL_LOCK_DATA_CONNECT, CURL_LOCK_ACCESS_SINGLE)
#define CONNCACHE_UNLOCK(x) if ((x)->share) Curl_share_unlock(x, CURL_LOCK_DATA_CONNECT)

// 0x0000000140AFCB20
CURLMcode sub_0000000140AFCB20(Curl_multi* multi, Curl_easy* data)
{
    // First, make some basic checks that the CURLM handle is a good handle
    if (!(multi && multi->magic == CURL_MULTI_HANDLE))
        return CURLM_BAD_HANDLE;

    // Verify that we got a somewhat good easy handle too
    if (!(data && data->magic == CURLEASY_MAGIC_NUMBER))
        return CURLM_BAD_EASY_HANDLE;

    // Prevent users from adding same easy handle more than once and prevent adding to more than one multi stack
    if (data->multi)
        return CURLM_ADDED_ALREADY;

    if (multi->in_callback)
        return CURLM_RECURSIVE_API_CALL;

    // Initialize timeout list for this handle
    Curl_llist_init(&data->state_timeoutlist, nullptr);

    if (data->set_errorbuffer)
        data->set_errorbuffer[0] = 0;

    // set the easy handle
    multistate(data, 0);

    // for multi interface connections, we share DNS cache automatically if the easy handle's one is currently not set.
    if (!data->dns_hostcache || (data->dns_hostcachetype == 0))
    {
        data->dns_hostcache = &multi->hostcache;
        data->dns_hostcachetype = 1;
    }

    // Point to the shared or multi handle connection cache
    if (data->share && (data->share->specifier & (1 << CURL_LOCK_DATA_CONNECT)))
        data->state_conn_cache = &data->share->conn_cache;
    else
        data->state_conn_cache = &multi->conn_cache;
    data->state_lastconnect_id = -1;

    // This adds the new entry at the 'end' of the doubly-linked circular list of Curl_easy structs
    data->next = nullptr;   // end of the line
    if (multi->easyp)
    {
        Curl_easy* last = multi->easylp;
        last->next = data;
        data->prev = last;
        multi->easylp = data;   // the new last node
    }
    else
    {
        // first node, make prev NULL!
        data->prev = nullptr;
        multi->easylp = multi->easyp = data;    // both first and last
    }

    // make the Curl_easy refer back to this multi handle
    data->multi = multi;

    // Set the timeout for this handle to expire really soon so that it will be taken care of even when this handle is added in
    // the midst of operation when only the curl_multi_socket() API is used.
    sub_0000000140B00530(data, 0, EXPIRE_RUN_NOW);

    // increase the node-counter
    multi->num_easy++;

    // increase the alive-counter
    multi->num_alive++;

    // A somewhat crude work-around for a little glitch in Curl_update_timer()
    memset(&multi->timer_lastcall, 0, sizeof(multi->timer_lastcall));

    CONNCACHE_LOCK(data);
    // The closure handle only ever has default timeouts set. To improve the state somewhat we clone the timeouts from each added
    // handle so that the closure handle always has the same timeouts as the most recently added easy handle.
    data->state_conn_cache->closure_handle->set_timeout = data->set_timeout;
    data->state_conn_cache->closure_handle->set_server_response_timeout = data->set_server_response_timeout;
    data->state_conn_cache->closure_handle->set_no_signal = data->set_no_signal;
    CONNCACHE_UNLOCK(data);

    sub_0000000140B00490(multi);
    return CURLM_OK;
}
