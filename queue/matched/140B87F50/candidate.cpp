// libcurl lib/transfer.c: setup_range().

typedef void (*FreeFunc)(void* pMemory);
typedef char* (*D2StrdupCallback)(const char* szString);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
extern D2StrdupCallback gpfn_0000000141997938;   // 0x0000000141997938

char* sub_0000000140B96810(const char* szFormat, ...);   // 0x0000000140B96810
// iblis: differs curl_maprintf returns the allocated string; the definition declares it int

typedef long long curl_off_t;

enum CURLcode_140B87F50
{
    CURLE_OK = 0,
    CURLE_OUT_OF_MEMORY = 27,
};

struct Curl_easy_140B87F50
{
    char _unk0x0000[0x338];
    curl_off_t set_resume_from;             // 0x338 set.set_resume_from
    char _unk0x0340[0x818 - 0x340];
    char* set_str_range;                    // 0x818 set.str[STRING_SET_RANGE]
    char _unk0x0820[0x1150 - 0x820];
    char* state_range;                      // 0x1150 state.range
    curl_off_t state_resume_from;           // 0x1158 state.resume_from
    char _unk0x1160[0x127A - 0x1160];
    bool state_use_range;                   // 0x127A state.use_range
    bool state_rangestringalloc;            // 0x127B state.rangestringalloc
};

/*
 * setup_range() sets up the range string and the resume offset.
 */
// 0x0000000140B87F50
CURLcode_140B87F50 setup_range(Curl_easy_140B87F50* data)
{
    data->state_resume_from = data->set_resume_from;
    if (data->state_resume_from || data->set_str_range) {
        if (data->state_rangestringalloc)
            gpfn_0000000141997548(data->state_range);

        if (data->state_resume_from)
            data->state_range = sub_0000000140B96810("%I64d-", data->state_resume_from);
        else
            data->state_range = gpfn_0000000141997938(data->set_str_range);

        data->state_rangestringalloc = (data->state_range) ? true : false;

        if (!data->state_range)
            return CURLE_OUT_OF_MEMORY;

        /* tell ourselves to fetch this range */
        data->state_use_range = true;        /* enable range download */
    }
    else
        data->state_use_range = false; /* disable range download */

    return CURLE_OK;
}
