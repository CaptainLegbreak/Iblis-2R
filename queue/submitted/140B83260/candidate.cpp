// iblis: lang:c
// libcurl's Curl_cookie_loadfiles (lib/cookie.c, 7.6x), with Curl_share_lock/unlock and curl_slist_free_all inlined.
#include <stddef.h>

typedef enum { CURL_LOCK_DATA_NONE = 0, CURL_LOCK_DATA_SHARE, CURL_LOCK_DATA_COOKIE } curl_lock_data;
typedef enum { CURL_LOCK_ACCESS_NONE = 0, CURL_LOCK_ACCESS_SHARED, CURL_LOCK_ACCESS_SINGLE } curl_lock_access;

struct Easy_140B7A7D0;
typedef void (*curl_lock_function)(struct Easy_140B7A7D0* handle, curl_lock_data data, curl_lock_access locktype, void* userptr);
typedef void (*curl_unlock_function)(struct Easy_140B7A7D0* handle, curl_lock_data data, void* userptr);

struct Curl_share
{
    unsigned int magic;                     /* 0x00 */
    unsigned int specifier;                 /* 0x04 */
    unsigned int dirty;                     /* 0x08 */
    curl_lock_function lockfunc;            /* 0x10 */
    curl_unlock_function unlockfunc;        /* 0x18 */
    void* clientdata;                       /* 0x20 */
};

struct curl_slist
{
    char* data;
    struct curl_slist* next;
};

struct CookieInfo;

struct Easy_140B7A7D0
{
    char aUnknown000[0xE8];
    struct Curl_share* share;               /* 0x0E8 */
    char aUnknown0F0[0xACD - 0xF0];
    unsigned char cookiesession;            /* 0xACD set.cookiesession */
    char aUnknownACE[0xB10 - 0xACE];
    struct curl_slist* cookielist;          /* 0xB10 state.cookielist */
    char aUnknownB18[0xB28 - 0xB18];
    struct CookieInfo* cookies;             /* 0xB28 */
};

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct CookieInfo* sub_0000000140B84900(struct Easy_140B7A7D0* data, const char* file, struct CookieInfo* inc, unsigned char newsession);   // 0x0000000140B84900
void sub_0000000140B80970(struct Easy_140B7A7D0* data, const char* fmt, ...);   // 0x0000000140B80970

static __inline void Curl_share_lock(struct Easy_140B7A7D0* data, curl_lock_data type, curl_lock_access accesstype)
{
    struct Curl_share* share = data->share;
    if (!share)
        return;
    if (share->specifier & (1 << type)) {
        if (share->lockfunc)
            share->lockfunc(data, type, accesstype, share->clientdata);
    }
}

static __inline void Curl_share_unlock(struct Easy_140B7A7D0* data, curl_lock_data type)
{
    struct Curl_share* share = data->share;
    if (!share)
        return;
    if (share->specifier & (1 << type)) {
        if (share->unlockfunc)
            share->unlockfunc(data, type, share->clientdata);
    }
}

static __inline void curl_slist_free_all(struct curl_slist* list)
{
    struct curl_slist* next;
    struct curl_slist* item;

    if (!list)
        return;

    item = list;
    do {
        next = item->next;
        gpfn_0000000141997548(item->data);
        item->data = NULL;
        gpfn_0000000141997548(item);
        item = next;
    } while (next);
}

// 0x0000000140B83260
void sub_0000000140B83260(struct Easy_140B7A7D0* data)
{
    struct curl_slist* list = data->cookielist;
    if (list) {
        Curl_share_lock(data, CURL_LOCK_DATA_COOKIE, CURL_LOCK_ACCESS_SINGLE);
        while (list) {
            struct CookieInfo* newcookies = sub_0000000140B84900(data, list->data, data->cookies, data->cookiesession);
            if (!newcookies)
                sub_0000000140B80970(data, "ignoring failed cookie_init for %s\n", list->data);
            else
                data->cookies = newcookies;
            list = list->next;
        }
        curl_slist_free_all(data->cookielist);
        data->cookielist = NULL;
        Curl_share_unlock(data, CURL_LOCK_DATA_COOKIE);
    }
}
