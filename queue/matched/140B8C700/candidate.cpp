// iblis: lang:c
// multissl_setup of libcurl's lib/vtls/vtls.c, with its backend argument always null.
struct Curl_ssl
{
    int nId;                    // 0x00
    const char* szName;         // 0x08
};

typedef void (*curl_free_callback)(void* pMemory);

extern const struct Curl_ssl* g_0000000141998608;   // 0x0000000141998608
// iblis: differs its real type (curl's Curl_ssl); the other units know only the slots they call
extern const struct Curl_ssl g_00000001416A8190;   // 0x00000001416A8190
extern const struct Curl_ssl* g_0000000141D1C810[];   // 0x0000000141D1C810
extern curl_free_callback gpfn_0000000141997548;   // 0x0000000141997548
char* sub_0000000140BA2020(const char* szVariable);   // 0x0000000140BA2020
// Curl_raw_toupper and Curl_strcasecompare (lib/strcase.c), the second verified on its own as 0x140BA0270; defined here,
// static, because the compiler has to see that it writes nothing (LTCG saw it).
static char raw_toupper(char in)
{
    if (in >= 'a' && in <= 'z')
        return (char)('A' + in - 'a');
    return in;
}

// 0x0000000140BA0270
static __declspec(noinline) int sub_0000000140BA0270(const char* first, const char* second)
{
    while (*first && *second)
    {
        if (raw_toupper(*first) != raw_toupper(*second))
            break;
        first++;
        second++;
    }
    return raw_toupper(*first) == raw_toupper(*second);
}

// 0x0000000140B8C700
int sub_0000000140B8C700(void)
{
    char* env_tmp;

    if (g_0000000141998608 != &g_00000001416A8190)
        return 1;
    if (!g_0000000141D1C810[0])
        return 1;
    env_tmp = sub_0000000140BA2020("CURL_SSL_BACKEND");
    if (env_tmp)
    {
        int i;
        for (i = 0; g_0000000141D1C810[i]; i++)
        {
            if (sub_0000000140BA0270(env_tmp, g_0000000141D1C810[i]->szName))
            {
                g_0000000141998608 = g_0000000141D1C810[i];
                gpfn_0000000141997548(env_tmp);
                return 0;
            }
        }
    }
    g_0000000141998608 = g_0000000141D1C810[0];
    gpfn_0000000141997548(env_tmp);
    return 0;
}
