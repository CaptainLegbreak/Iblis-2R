// curl's setstropt_userpwd (lib/setopt.c): splits "user:password" into its parts, frees the old ones and stores the
// new ones; a login that starts with ':' gives an empty user name rather than none.
#include <string.h>

typedef void (*FreeFunc_140B7F730)(void* pMemory);
typedef char* (*StrdupFunc_140B7BC80)(const char* pText);
extern FreeFunc_140B7F730 gpfn_0000000141997548;     // 0x0000000141997548
extern StrdupFunc_140B7BC80 gpfn_0000000141997938;   // 0x0000000141997938
extern const char g_00000001415F6C40[];               // 0x00000001415F6C40

#define CURLE_OK 0
#define CURLE_OUT_OF_MEMORY 27

// Curl_parse_login_details
int sub_0000000140B88CB0(const char* login, const unsigned long long len, char** userp, char** passwdp, char** optionsp);   // 0x0000000140B88CB0

// 0x0000000140B7BC80
int setstropt_userpwd(char* option, char** userp, char** passwdp)
{
    int result = CURLE_OK;
    char* user = nullptr;
    char* passwd = nullptr;

    if (option)
    {
        result = sub_0000000140B88CB0(option, strlen(option), (userp ? &user : nullptr),
                                          (passwdp ? &passwd : nullptr), nullptr);
    }

    if (!result)
    {
        if (userp)
        {
            if (!user && option && option[0] == ':')
            {
                user = gpfn_0000000141997938(g_00000001415F6C40);
                if (!user)
                    result = CURLE_OUT_OF_MEMORY;
            }

            gpfn_0000000141997548(*userp);
            *userp = nullptr;
            *userp = user;
        }

        if (passwdp)
        {
            gpfn_0000000141997548(*passwdp);
            *passwdp = nullptr;
            *passwdp = passwd;
        }
    }

    return result;
}
