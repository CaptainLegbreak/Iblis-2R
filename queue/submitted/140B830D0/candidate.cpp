// iblis: lang:c
// libcurl lib/cookie.c: cookiehash, with isip, get_top_domain, cookie_hash_domain and Curl_memrchr inlined.
typedef unsigned long long size_t;
extern size_t strlen(const char*);
#pragma intrinsic(strlen)
#define NULL ((void*)0)
#define COOKIE_HASH_SIZE 256

struct in_addr
{
    unsigned int s_addr;
};
int Curl_inet_pton(const char* af, const char* src, void* dst);   // 0x0000000140BA08D0

static char Curl_raw_toupper(char in)
{
    if (in >= 'a' && in <= 'z')
        return (char)('A' + in - 'a');
    return in;
}

static void* Curl_memrchr(const void* s, int c, size_t n)
{
    if (n > 0)
    {
        const unsigned char* p = s;
        const unsigned char* q = s;

        p += n - 1;
        while (p >= q)
        {
            if (*p == (unsigned char)c)
                return (void*)p;
            p--;
        }
    }
    return NULL;
}

static int isip(const char* domain)
{
    struct in_addr addr;
    if (Curl_inet_pton(domain, domain, &addr))
        return 1;
    return 0;
}

static const char* get_top_domain(const char* const domain, size_t* outlen)
{
    size_t len;
    const char* first = NULL;
    const char* last;

    if (!domain)
        return NULL;

    len = strlen(domain);
    last = Curl_memrchr(domain, '.', len);
    if (last)
    {
        first = Curl_memrchr(domain, '.', (size_t)(last - domain));
        if (first)
            len -= (size_t)(++first - domain);
    }

    if (outlen)
        *outlen = len;

    return first ? first : domain;
}

static size_t cookie_hash_domain(const char* domain, const size_t len)
{
    const char* end = domain + len;
    size_t h = 5381;

    while (domain < end)
    {
        h += h << 5;
        h ^= Curl_raw_toupper(*domain++);
    }

    return (h % COOKIE_HASH_SIZE);
}

// 0x0000000140B830D0
size_t sub_0000000140B830D0(const char* const domain)
{
    const char* top;
    size_t len;

    if (!domain || isip(domain))
        return 0;

    return cookie_hash_domain(get_top_domain(domain, &len), len);
}
