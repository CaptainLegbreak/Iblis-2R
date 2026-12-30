// curl_multi_perform of libcurl 7.75.0, lib/multi.c (curl licence, Copyright Daniel Stenberg and contributors), with the
// members of its structures that the function needs and Curl_now (lib/timeval.c) and Curl_splaygetbest (lib/splay.c) as they
// were inlined.
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* pCount);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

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
struct Curl_tree;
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
    char pad020[0x90];
    Curl_tree* timetree;                    // 0x0B0
    char pad0B8[0x30];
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

struct Curl_tree
{
    Curl_tree* smaller;                     // 0x00  smaller node
    Curl_tree* larger;                      // 0x08  larger node
    Curl_tree* samen;                       // 0x10  points to the next node with identical key
    Curl_tree* samep;                       // 0x18  points to the prev node with identical key
    curltime key;                           // 0x20  this node's "sort" key
    void* payload;                          // 0x30  data the splay code doesn't care about
};

extern bool g_0000000142533680;             // 0x0000000142533680
extern long long g_0000000142533678;        // 0x0000000142533678
extern const curltime g_0000000141CFBEA8;   // 0x0000000141CFBEA8
#define Curl_isVistaOrGreater g_0000000142533680
#define Curl_freq g_0000000142533678

// Curl_splay
Curl_tree* sub_0000000140B19900(curltime i, Curl_tree* t);   // 0x0000000140B19900
// iblis: differs this is the library's own prototype
// add_next_timeout
CURLMcode sub_0000000140AFFCE0(curltime now, Curl_multi* multi, Curl_easy* d);   // 0x0000000140AFFCE0
// multi_runsingle
CURLMcode sub_0000000140AFDB90(Curl_multi* multi, curltime* nowp, Curl_easy* data);   // 0x0000000140AFDB90
// Curl_update_timer
CURLMcode sub_0000000140B00490(Curl_multi* multi);   // 0x0000000140B00490
// iblis: differs this is the library's own prototype

static __forceinline curltime Curl_now()
{
    curltime now;
    if (Curl_isVistaOrGreater)
    {
        // QPC timer might have issues pre-Vista
        long long count;
        QueryPerformanceCounter(&count);
        now.tv_sec = count / Curl_freq;
        now.tv_usec = (int)((count % Curl_freq) * 1000000 / Curl_freq);
    }
    else
    {
        const unsigned long milliseconds = GetTickCount();
        now.tv_sec = milliseconds / 1000;
        now.tv_usec = (milliseconds % 1000) * 1000;
    }
    return now;
}

static __forceinline long Curl_splaycomparekeys(const curltime& i, const curltime& j)
{
    if (i.tv_sec < j.tv_sec)
        return -1;
    if (i.tv_sec > j.tv_sec)
        return 1;
    if (i.tv_usec < j.tv_usec)
        return -1;
    if (i.tv_usec > j.tv_usec)
        return 1;
    return 0;
}

static __forceinline Curl_tree* Curl_splaygetbest(curltime i, Curl_tree* t, Curl_tree** removed)
{
    Curl_tree* x;

    if (!t)
    {
        *removed = nullptr;     // none removed since there was no root
        return nullptr;
    }

    // find smallest
    t = sub_0000000140B19900(g_0000000141CFBEA8, t);
    if (Curl_splaycomparekeys(i, t->key) < 0)
    {
        // even the smallest is too big
        *removed = nullptr;
        return t;
    }

    // FIRST! Check if there is a list with identical keys
    x = t->samen;
    if (x != t)
    {
        // there is, pick one from the list; 'x' is the new root node
        x->key = t->key;
        x->larger = t->larger;
        x->smaller = t->smaller;
        x->samep = t->samep;
        t->samep->samen = x;

        *removed = t;
        return x;               // new root
    }

    // we splayed the tree to the smallest element, there is no smaller
    x = t->larger;
    *removed = t;

    return x;
}

// 0x0000000140AFF500
CURLMcode sub_0000000140AFF500(Curl_multi* multi, int* running_handles)
{
    Curl_easy* data;
    CURLMcode returncode = CURLM_OK;
    Curl_tree* t;
    curltime now = Curl_now();

    if (!(multi && multi->magic == CURL_MULTI_HANDLE))
        return CURLM_BAD_HANDLE;

    if (multi->in_callback)
        return CURLM_RECURSIVE_API_CALL;

    data = multi->easyp;
    while (data)
    {
        CURLMcode result;

        result = sub_0000000140AFDB90(multi, &now, data);

        if (result)
            returncode = result;

        data = data->next;      // operate on next handle
    }

    // Simply remove all expired timers from the splay since handles are dealt with unconditionally by this function and
    // curl_multi_timeout() requires that already passed/handled expire times are removed from the splay.
    do
    {
        multi->timetree = Curl_splaygetbest(now, multi->timetree, &t);
        if (t)
            // the removed may have another timeout in queue
            (void)sub_0000000140AFFCE0(now, multi, static_cast<Curl_easy*>(t->payload));

    } while (t);

    *running_handles = multi->num_alive;

    if (CURLM_OK >= returncode)
        sub_0000000140B00490(multi);

    return returncode;
}
