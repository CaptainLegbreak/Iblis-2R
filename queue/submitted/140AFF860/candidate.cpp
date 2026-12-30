// singlesocket of libcurl 7.75.0, lib/multi.c (curl licence, Copyright Daniel Stenberg and contributors), with the members of its
// structures that the function needs and sh_delentry and Curl_hash_delete (lib/hash.c) as they were inlined.
extern "C" void* __cdecl memcpy(void* pTo, const void* pFrom, unsigned long long nSize);

typedef unsigned long long size_t;
typedef unsigned long long curl_socket_t;
#define CURL_SOCKET_BAD (~(curl_socket_t)0)
typedef int CURLMcode;
#define CURLM_OK 0
#define CURLM_OUT_OF_MEMORY 3
#define MAX_SOCKSPEREASYHANDLE 5
#define GETSOCK_READSOCK(x) (1 << (x))
#define GETSOCK_WRITESOCK(x) (1 << ((x) + 16))
#define CURL_POLL_NONE 0
#define CURL_POLL_IN 1
#define CURL_POLL_OUT 2
#define CURL_POLL_REMOVE 4

struct curl_llist_element
{
    void* ptr;                              // 0x00
    curl_llist_element* prev;               // 0x08
    curl_llist_element* next;               // 0x10
};
struct curl_llist
{
    curl_llist_element* head;               // 0x00
    curl_llist_element* tail;               // 0x08
    void (*dtor)(void*, void*);             // 0x10
    size_t size;                            // 0x18
};
struct curl_hash
{
    curl_llist* table;                      // 0x00
    size_t (*hash_func)(void* key, size_t key_length, size_t slots_num);    // 0x08
    size_t (*comp_func)(void* key1, size_t key1_len, void* key2, size_t key2_len);  // 0x10
    void (*dtor)(void*);                    // 0x18
    int slots;                              // 0x20
    size_t size;                            // 0x28
};
struct curl_hash_element
{
    curl_llist_element list;                // 0x00
    void* ptr;                              // 0x18
    size_t key_len;                         // 0x20
    char key[1];                            // 0x28
};
struct Curl_sh_entry
{
    curl_hash transfers;                    // 0x00  hash of transfers using this socket
    unsigned int action;                    // 0x30  what combined action READ/WRITE this socket waits for
    unsigned int users;                     // 0x34  number of transfers using this
    void* socketp;                          // 0x38
    unsigned int readers;                   // 0x40  this many transfers want to read
    unsigned int writers;                   // 0x44  this many transfers want to write
};
struct Curl_easy
{
    char pad000[0x88];
    curl_socket_t sockets[MAX_SOCKSPEREASYHANDLE];  // 0x88
    int actions[MAX_SOCKSPEREASYHANDLE];    // 0xB0
    int numsocks;                           // 0xC4
};
typedef int (*curl_socket_callback)(Curl_easy* easy, curl_socket_t s, int what, void* userp, void* socketp);
struct Curl_multi
{
    char pad000[0x60];
    curl_socket_callback socket_cb;         // 0x60
    void* socket_userp;                     // 0x68
    char pad070[0x48];
    curl_hash sockhash;                     // 0xB8
};

// multi_getsock
int sub_0000000140AFD540(Curl_easy* data, curl_socket_t* socks);   // 0x0000000140AFD540
// iblis: differs this is the library's own prototype
// sh_getentry
Curl_sh_entry* sub_0000000140AFC570(curl_hash* sh, curl_socket_t s);   // 0x0000000140AFC570
// iblis: differs this is the library's own prototype
// sh_addentry
Curl_sh_entry* sub_0000000140AFC640(curl_hash* sh, curl_socket_t s);   // 0x0000000140AFC640
// iblis: differs this is the library's own prototype
// Curl_hash_add
void* sub_0000000140B19C60(curl_hash* h, void* key, size_t key_len, void* p);   // 0x0000000140B19C60
// iblis: differs this is the library's own prototype
// Curl_hash_destroy
void sub_0000000140B19E60(curl_hash* h);   // 0x0000000140B19E60
// iblis: differs this is the library's own prototype
// Curl_hash_delete
int sub_0000000140B19DC0(curl_hash* h, void* key, size_t key_len);   // 0x0000000140B19DC0
// Curl_llist_remove
void sub_0000000140B19870(curl_llist* list, curl_llist_element* e, void* user);   // 0x0000000140B19870
// iblis: differs this is the library's own prototype

static __forceinline int Curl_hash_delete(curl_hash* h, void* key, size_t key_len)
{
    curl_llist_element* le;
    curl_llist* l = &h->table[h->hash_func(key, key_len, h->slots)];

    for (le = l->head; le; le = le->next)
    {
        curl_hash_element* he = static_cast<curl_hash_element*>(le->ptr);
        if (h->comp_func(he->key, he->key_len, key, key_len))
        {
            sub_0000000140B19870(l, le, h);
            --h->size;
            return 0;
        }
    }
    return 1;
}

static __forceinline void sh_delentry(Curl_sh_entry* entry, curl_hash* sh, curl_socket_t s)
{
    sub_0000000140B19E60(&entry->transfers);

    // We remove the hash entry. This will end up in a call to sh_freeentry().
    sub_0000000140B19DC0(sh, &s, sizeof(curl_socket_t));
}

// Checks what sockets we deal with and their "action state" and if we have a different state in any of those sockets from last time
// we call the callback accordingly.
// 0x0000000140AFF860
CURLMcode sub_0000000140AFF860(Curl_multi* multi, Curl_easy* data)
{
    curl_socket_t socks[MAX_SOCKSPEREASYHANDLE];
    int i;
    Curl_sh_entry* entry;
    curl_socket_t s;
    int num;
    unsigned int curraction;
    int actions[MAX_SOCKSPEREASYHANDLE];

    for (i = 0; i < MAX_SOCKSPEREASYHANDLE; i++)
        socks[i] = CURL_SOCKET_BAD;

    // Fill in the 'current' struct with the state as it is now: what sockets to supervise and for what actions
    curraction = sub_0000000140AFD540(data, socks);

    // We have 0 .. N sockets already and we get to know about the 0 .. M sockets we should have from now on. Detect the
    // differences, remove no longer supervised ones and add new ones

    // walk over the sockets we got right now
    for (i = 0; (i < MAX_SOCKSPEREASYHANDLE) && (curraction & (GETSOCK_READSOCK(i) | GETSOCK_WRITESOCK(i))); i++)
    {
        unsigned int action = CURL_POLL_NONE;
        unsigned int prevaction = 0;
        unsigned int comboaction;
        bool sincebefore = false;

        s = socks[i];

        // get it from the hash
        entry = sub_0000000140AFC570(&multi->sockhash, s);

        if (curraction & GETSOCK_READSOCK(i))
            action |= CURL_POLL_IN;
        if (curraction & GETSOCK_WRITESOCK(i))
            action |= CURL_POLL_OUT;

        actions[i] = action;
        if (entry)
        {
            // check if new for this transfer
            int j;
            for (j = 0; j < data->numsocks; j++)
            {
                if (s == data->sockets[j])
                {
                    prevaction = data->actions[j];
                    sincebefore = true;
                    break;
                }
            }
        }
        else
        {
            // this is a socket we didn't have before, add it to the hash!
            entry = sub_0000000140AFC640(&multi->sockhash, s);
            if (!entry)
                // fatal
                return CURLM_OUT_OF_MEMORY;
        }
        if (sincebefore && (prevaction != action))
        {
            // Socket was used already, but different action now
            if (prevaction & CURL_POLL_IN)
                entry->readers--;
            if (prevaction & CURL_POLL_OUT)
                entry->writers--;
            if (action & CURL_POLL_IN)
                entry->readers++;
            if (action & CURL_POLL_OUT)
                entry->writers++;
        }
        else if (!sincebefore)
        {
            // a new user
            entry->users++;
            if (action & CURL_POLL_IN)
                entry->readers++;
            if (action & CURL_POLL_OUT)
                entry->writers++;

            // add 'data' to the transfer hash on this socket!
            if (!sub_0000000140B19C60(&entry->transfers, &data, sizeof(Curl_easy*), data))
                return CURLM_OUT_OF_MEMORY;
        }

        comboaction = (entry->writers ? CURL_POLL_OUT : 0) | (entry->readers ? CURL_POLL_IN : 0);

        // socket existed before and has the same action set as before
        if (sincebefore && (entry->action == comboaction))
            // same, continue
            continue;

        if (multi->socket_cb)
            multi->socket_cb(data, s, comboaction, multi->socket_userp, entry->socketp);

        entry->action = comboaction;    // store the current action state
    }

    num = i;    // number of sockets

    // when we've walked over all the sockets we should have right now, we must make sure to detect sockets that are removed
    for (i = 0; i < data->numsocks; i++)
    {
        int j;
        bool stillused = false;
        s = data->sockets[i];
        for (j = 0; j < num; j++)
        {
            if (s == socks[j])
            {
                // this is still supervised
                stillused = true;
                break;
            }
        }
        if (stillused)
            continue;

        entry = sub_0000000140AFC570(&multi->sockhash, s);
        // if this is NULL here, the socket has been closed and notified so already by Curl_multi_closed()
        if (entry)
        {
            int oldactions = data->actions[i];
            // this socket has been removed. Decrease user count
            entry->users--;
            if (oldactions & CURL_POLL_OUT)
                entry->writers--;
            if (oldactions & CURL_POLL_IN)
                entry->readers--;
            if (!entry->users)
            {
                if (multi->socket_cb)
                    multi->socket_cb(data, s, CURL_POLL_REMOVE, multi->socket_userp, entry->socketp);
                sh_delentry(entry, &multi->sockhash, s);
            }
            else
            {
                // still users, but remove this handle as a user of this socket
                Curl_hash_delete(&entry->transfers, &data, sizeof(Curl_easy*));
            }
        }
    }

    memcpy(data->sockets, socks, num * sizeof(curl_socket_t));
    memcpy(data->actions, actions, num * sizeof(int));
    data->numsocks = num;
    return CURLM_OK;
}
