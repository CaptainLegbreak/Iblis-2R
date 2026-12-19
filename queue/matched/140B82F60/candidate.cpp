// libcurl's Curl_closesocket: closes a connection's socket through the application's close callback when one is
// set (unless it is the accepted secondary socket), otherwise with closesocket(); the multi handle is told first.
typedef unsigned long long curl_socket_t;

extern "C" __declspec(dllimport) int __stdcall closesocket(curl_socket_t s);

typedef int (*curl_closesocket_callback)(void* clientp, curl_socket_t item);

struct Curl_multi
{
    char pad00[0x18A];
    bool in_callback;                       // 0x18A
};

struct Curl_easy
{
    char pad00[0xD8];
    struct Curl_multi* multi;               // 0xD8
    struct Curl_multi* multi_easy;          // 0xE0
};

struct connectdata
{
    char pad00[0x58];
    curl_closesocket_callback fclosesocket; // 0x58
    void* closesocket_client;               // 0x60
    char pad68[0x188];
    curl_socket_t sock[2];                  // 0x1F0
    char pad200[0x1C1];
    bool sock_accepted;                     // 0x3C1
};

void sub_0000000140B79BA0(struct Curl_easy* data, curl_socket_t s);   // 0x0000000140B79BA0

static void Curl_set_in_callback(struct Curl_easy* data, bool value)
{
    if (data)
    {
        if (data->multi_easy)
            data->multi_easy->in_callback = value;
        else if (data->multi)
            data->multi->in_callback = value;
    }
}

// 0x0000000140B82F60
int sub_0000000140B82F60(struct Curl_easy* data, struct connectdata* conn, curl_socket_t sock)
{
    if (conn && conn->fclosesocket)
    {
        if (sock == conn->sock[1] && conn->sock_accepted)
            conn->sock_accepted = false;
        else
        {
            int rc;
            sub_0000000140B79BA0(data, sock);
            Curl_set_in_callback(data, true);
            rc = conn->fclosesocket(conn->closesocket_client, sock);
            Curl_set_in_callback(data, false);
            return rc;
        }
    }

    if (conn)
        sub_0000000140B79BA0(data, sock);

    closesocket(sock);

    return 0;
}
