// libcurl's Curl_open (lib/url.c): allocates and initialises a new easy handle.
typedef void* (*AllocFunc_140B8E030)(unsigned long long nCount, unsigned long long nSize);
typedef void (*FreeFunc)(void* pMemory);
extern AllocFunc_140B8E030 g_0000000141997AF8;   // 0x0000000141997AF8
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

#define calloc(n, s) g_0000000141997AF8((n), (s))
#define free(p) gpfn_0000000141997548(p)

struct dynbuf
{
    char* bufr;                             // 0x00
    unsigned long long leng;                // 0x08
    unsigned long long allc;                // 0x10
    unsigned long long toobig;              // 0x18
};

struct Curl_easy
{
    unsigned int magic;                     // 0x000
    char pad004[0xB6C - 4];
    int progress_flags;                     // 0xB6C
    char padB70[0xCE0 - 0xB70];
    long lastconnect_id;                    // 0xCE0
    char padCE4[4];
    dynbuf headerb;                         // 0xCE8
    char padD08[0xD18 - 0xD08];
    long long current_speed;                // 0xD18
    char padD20[0xE50 - 0xD20];
    void* resolver;                         // 0xE50
    char padE58[0x1370 - 0xE58];
};

struct Owner_140B8BDA0;
int sub_0000000140B8C7D0(Owner_140B8BDA0* data);   // 0x0000000140B8C7D0
int sub_0000000140B85C70(Curl_easy* data);   // 0x0000000140B85C70
// iblis: differs Curl_init_userdefined returns its CURLcode, which Curl_open checks; another unit declares it void
struct Owner_140B855D0;
void sub_0000000140B855D0(Owner_140B855D0* pThis);   // 0x0000000140B855D0

#define Curl_init_userdefined(data) sub_0000000140B85C70(data)
#define Curl_initinfo(data) sub_0000000140B8C7D0((Owner_140B8BDA0*)(data))
#define Curl_freeset(data) sub_0000000140B855D0((Owner_140B855D0*)(data))

static inline int Curl_resolver_init(Curl_easy* easy, void** resolver)
{
    *resolver = calloc(1, 16);
    if (!*resolver)
        return 27;
    return 0;
}

static inline void Curl_resolver_cleanup(void* resolver)
{
    free(resolver);
}

static inline void Curl_dyn_init(dynbuf* s, unsigned long long toobig)
{
    s->bufr = 0;
    s->leng = 0;
    s->allc = 0;
    s->toobig = toobig;
}

static inline void Curl_dyn_free(dynbuf* s)
{
    free(s->bufr);
    s->bufr = 0;
    s->leng = s->allc = 0;
}

// 0x0000000140B85F30
int sub_0000000140B85F30(Curl_easy** curl)
{
    int result;
    Curl_easy* data;

    data = (Curl_easy*)calloc(1, sizeof(Curl_easy));
    if (!data)
        return 27;

    data->magic = 0xc0dedbad;

    result = Curl_resolver_init(data, &data->resolver);
    if (result)
    {
        free(data);
        return result;
    }

    result = Curl_init_userdefined(data);
    if (!result)
    {
        Curl_dyn_init(&data->headerb, 0x19000);
        Curl_initinfo(data);

        data->lastconnect_id = -1;

        data->progress_flags |= 0x10;
        data->current_speed = -1;
    }

    if (result)
    {
        Curl_resolver_cleanup(data->resolver);
        Curl_dyn_free(&data->headerb);
        Curl_freeset(data);
        free(data);
        data = 0;
    }
    else
        *curl = data;

    return result;
}
