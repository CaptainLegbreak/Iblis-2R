// iblis: lang:c
// libcurl's destroy_async_data (asyn-thread.c): stops or joins the resolver thread, frees its data and closes the
// wake-up socket, then frees the host name.
typedef unsigned long long curl_socket_t;

typedef struct CRITICAL_SECTION
{
    char aData[0x28];
} CRITICAL_SECTION;
__declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
__declspec(dllimport) int __stdcall CloseHandle(void* hObject);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
__declspec(dllimport) int __stdcall closesocket(curl_socket_t s);

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Curl_easy;
void sub_0000000140B79BA0(struct Curl_easy* data, curl_socket_t s);   // 0x0000000140B79BA0

struct thread_sync_data
{
    CRITICAL_SECTION* mtx;                  // 0x00
    int done;                               // 0x08
    char pad0C[0x0C];
    struct Curl_easy* data;                 // 0x18
    curl_socket_t sock_pair[2];             // 0x20
};

void sub_0000000140B8D700(struct thread_sync_data* tsd);   // 0x0000000140B8D700

struct thread_data
{
    void* thread_hnd;                       // 0x00
    char pad08[0x10];
    struct thread_sync_data tsd;            // 0x18
};

struct Curl_async
{
    char* hostname;                         // 0x00
    char pad08[0x08];
    struct thread_data* tdata;              // 0x10
};

static int Curl_thread_join(void** hnd)
{
    int ret = (WaitForSingleObjectEx(*hnd, 0xFFFFFFFF, 0) == 0);
    CloseHandle(*hnd);
    *hnd = 0;
    return ret;
}

// 0x0000000140B8D9C0
void sub_0000000140B8D9C0(struct Curl_async* async)
{
    if (async->tdata)
    {
        struct thread_data* td = async->tdata;
        int done;
        curl_socket_t sock_rd = td->tsd.sock_pair[0];
        struct Curl_easy* data = td->tsd.data;

        EnterCriticalSection(td->tsd.mtx);
        done = td->tsd.done;
        td->tsd.done = 1;
        LeaveCriticalSection(td->tsd.mtx);

        if (!done)
        {
            CloseHandle(td->thread_hnd);
        }
        else
        {
            if (td->thread_hnd != 0)
                Curl_thread_join(&td->thread_hnd);
            sub_0000000140B8D700(&td->tsd);
            gpfn_0000000141997548(async->tdata);
        }
        sub_0000000140B79BA0(data, sock_rd);
        closesocket(sock_rd);
    }
    async->tdata = 0;
    gpfn_0000000141997548(async->hostname);
    async->hostname = 0;
}
