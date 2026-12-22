// libcurl's Curl_he2ai (lib/curl_addrinfo.c): makes a Curl_addrinfo list from a hostent.
typedef void* (*AllocFunc_140B8E030)(unsigned long long nCount, unsigned long long nSize);
typedef void (*FreeFunc)(void* pMemory);
extern AllocFunc_140B8E030 g_0000000141997AF8;   // 0x0000000141997AF8
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

#define calloc(n, s) g_0000000141997AF8((n), (s))
#define free(p) gpfn_0000000141997548(p)

extern "C" __declspec(dllimport) unsigned short __stdcall htons(unsigned short hostshort);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)

struct hostent
{
    char* h_name;                           // 0x00
    char** h_aliases;                       // 0x08
    short h_addrtype;                       // 0x10
    short h_length;                         // 0x12
    char** h_addr_list;                     // 0x18
};

struct sockaddr;
struct sockaddr_in
{
    short sin_family;                       // 0x00
    unsigned short sin_port;                // 0x02
    unsigned int sin_addr;                  // 0x04
    char sin_zero[8];                       // 0x08
};

struct Curl_addrinfo
{
    int ai_flags;                           // 0x00
    int ai_family;                          // 0x04
    int ai_socktype;                        // 0x08
    int ai_protocol;                        // 0x0C
    int ai_addrlen;                         // 0x10
    char* ai_canonname;                     // 0x18
    sockaddr* ai_addr;                      // 0x20
    Curl_addrinfo* ai_next;                 // 0x28
};

inline void Curl_freeaddrinfo(Curl_addrinfo* cahead)
{
    Curl_addrinfo* canext;
    for (Curl_addrinfo* ca = cahead; ca; ca = canext)
    {
        canext = ca->ai_next;
        free(ca);
    }
}

// 0x0000000140BA62E0
Curl_addrinfo* sub_0000000140BA62E0(const hostent* he, int port)
{
    Curl_addrinfo* prevai = nullptr;
    Curl_addrinfo* firstai = nullptr;
    int result = 0;
    int i;
    char* curr;

    if (!he)
        return nullptr;

    for (i = 0; (curr = he->h_addr_list[i]) != nullptr; i++)
    {
        unsigned long long ss_size = sizeof(sockaddr_in);
        unsigned long long namelen = strlen(he->h_name) + 1;

        Curl_addrinfo* ai = (Curl_addrinfo*)calloc(1, sizeof(Curl_addrinfo) + ss_size + namelen);
        if (!ai)
        {
            result = 6;
            break;
        }
        ai->ai_addr = (sockaddr*)((char*)ai + sizeof(Curl_addrinfo));
        ai->ai_canonname = (char*)ai->ai_addr + ss_size;
        memcpy(ai->ai_canonname, he->h_name, namelen);

        if (!firstai)
            firstai = ai;
        if (prevai)
            prevai->ai_next = ai;

        ai->ai_family = he->h_addrtype;
        ai->ai_socktype = 1;
        ai->ai_addrlen = (int)ss_size;

        switch (ai->ai_family)
        {
        case 2:
            sockaddr_in* addr = (sockaddr_in*)ai->ai_addr;
            memcpy(&addr->sin_addr, curr, 4);
            addr->sin_family = he->h_addrtype;
            addr->sin_port = htons((unsigned short)port);
            break;
        }
        prevai = ai;
    }

    if (result)
    {
        Curl_freeaddrinfo(firstai);
        firstai = nullptr;
    }
    return firstai;
}
