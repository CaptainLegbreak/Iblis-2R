// iblis: lang:c
// libcurl's Curl_multi_closed: tells the application a socket is gone and drops it from the multi's socket hash.
typedef unsigned long long curl_socket_t;

typedef struct HashTable_140B764E0 HashTable_140B764E0;
typedef struct Hash_140B93D30 Hash_140B93D30;
typedef struct Curl_hash_0000000140B93DD0 Curl_hash_0000000140B93DD0;

void* sub_0000000140B764E0(HashTable_140B764E0* pTable, long long nKey);   // 0x0000000140B764E0
int sub_0000000140B93D30(Hash_140B93D30* pHash, void* pKey, unsigned long long nKeyLength);   // 0x0000000140B93D30
void sub_0000000140B93DD0(Curl_hash_0000000140B93DD0* h);   // 0x0000000140B93DD0

typedef int (*curl_socket_callback)(void* easy, curl_socket_t s, int what, void* userp, void* socketp);

struct Curl_sh_entry
{
    char transfers[0x38];                   // 0x00 (a Curl_hash)
    void* socketp;                          // 0x38
};

struct Curl_multi
{
    char pad00[0x60];
    curl_socket_callback socket_cb;         // 0x60
    void* socket_userp;                     // 0x68
    char pad70[0x48];
    char sockhash[0x30];                    // 0xB8 (a Curl_hash)
};

struct Curl_easy
{
    char pad00[0xD8];
    struct Curl_multi* multi;               // 0xD8
};

#define CURL_POLL_REMOVE 4

static void sh_delentry(struct Curl_sh_entry* entry, void* sh, curl_socket_t s)
{
    sub_0000000140B93DD0((Curl_hash_0000000140B93DD0*)entry->transfers);
    sub_0000000140B93D30((Hash_140B93D30*)sh, (char*)&s, sizeof(curl_socket_t));
}

// 0x0000000140B79BA0
void sub_0000000140B79BA0(struct Curl_easy* data, curl_socket_t s)
{
    if (data) {
        struct Curl_multi* multi = data->multi;
        if (multi) {
            struct Curl_sh_entry* entry = (struct Curl_sh_entry*)sub_0000000140B764E0((HashTable_140B764E0*)multi->sockhash, (long long)s);
            if (entry) {
                if (multi->socket_cb)
                    multi->socket_cb(data, s, CURL_POLL_REMOVE, multi->socket_userp, entry->socketp);
                sh_delentry(entry, multi->sockhash, s);
            }
        }
    }
}
