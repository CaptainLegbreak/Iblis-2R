// multi_runsingle of libcurl 7.75.0, lib/multi.c (curl licence, Copyright Daniel Stenberg and contributors), with the members of
// its structures that the function needs and the library's other functions as they were inlined: mstate, multi_ischanged,
// process_pending_handles, multi_addmsg, protocol_connecting, protocol_connect, multi_do, multi_do_more,
// Curl_detach_connnection, Curl_timediff (lib/timeval.c), Curl_conncontrol (lib/connect.c), Curl_connect and Curl_init_do's part
// (lib/url.c), Curl_resolver_is_resolved's choice and Curl_once_resolved (lib/hostip.c), Curl_connect_complete and
// Curl_connect_ongoing (lib/http_proxy.c), Curl_http_connect and add_haproxy_protocol_header (lib/http.c), Curl_dyn_init and
// Curl_dyn_add (lib/dynbuf.c) and Curl_pgrsLimitWaitTime (lib/progress.c).
typedef unsigned long long size_t;
typedef unsigned long long curl_socket_t;
typedef long long curl_off_t;
typedef long long timediff_t;
extern "C" void* memset(void*, int, size_t);
#pragma intrinsic(memset)
extern "C" size_t strlen(const char*);
#pragma intrinsic(strlen)
extern "C" char* strcpy(char*, const char*);
#pragma intrinsic(strcpy)

#define CURL_SOCKET_BAD (~(curl_socket_t)0)
#define CURL_OFF_T_MAX 0x7FFFFFFFFFFFFFFFLL
#define TIMEDIFF_T_MAX 0x7FFFFFFFFFFFFFFFLL
#define TIMEDIFF_T_MIN (-0x7FFFFFFFFFFFFFFFLL - 1)
#define CURLEASY_MAGIC_NUMBER 0xc0dedbadU
#define PROTOPT_DUAL (1 << 1)
#define PROTOPT_STREAM (1 << 9)
#define CURLPROTO_HTTPS (1 << 1)
#define CURLPROXY_HTTPS 2
#define TUNNEL_COMPLETE 2
#define DYN_HAXPROXY 2048
#define FIRSTSOCKET 0
#define CONNCTRL_KEEP 0
#define CONNCTRL_CONNECTION 1
#define CONNCTRL_STREAM 2
#define CURLMSG_DONE 1
#define Curl_h2_http_1_1_error(x) 0   // the library is built without HTTP/2

typedef int CURLcode;
#define CURLE_OK 0
#define CURLE_OUT_OF_MEMORY 27
#define CURLE_OPERATION_TIMEDOUT 28
#define CURLE_ABORTED_BY_CALLBACK 42
#define CURLE_SEND_ERROR 55
#define CURLE_RECV_ERROR 56
#define CURLE_NO_CONNECTION_AVAILABLE 89
#define CURLE_HTTP2_STREAM 92
typedef int CURLMcode;
#define CURLM_CALL_MULTI_PERFORM -1
#define CURLM_OK 0
#define CURLM_BAD_EASY_HANDLE 2
#define CURLM_INTERNAL_ERROR 4
enum { TIMER_NONE, TIMER_STARTOP, TIMER_STARTSINGLE };
enum { EXPIRE_CONNECTTIMEOUT = 2, EXPIRE_RUN_NOW = 8, EXPIRE_TIMEOUT = 10, EXPIRE_TOOFAST = 11 };
enum followtype { FOLLOW_NONE, FOLLOW_FAKE, FOLLOW_RETRY, FOLLOW_REDIR };
enum CURLMstate
{
    CURLM_STATE_INIT,
    CURLM_STATE_CONNECT_PEND,
    CURLM_STATE_CONNECT,
    CURLM_STATE_WAITRESOLVE,
    CURLM_STATE_WAITCONNECT,
    CURLM_STATE_WAITPROXYCONNECT,
    CURLM_STATE_SENDPROTOCONNECT,
    CURLM_STATE_PROTOCONNECT,
    CURLM_STATE_DO,
    CURLM_STATE_DOING,
    CURLM_STATE_DO_MORE,
    CURLM_STATE_DO_DONE,
    CURLM_STATE_PERFORM,
    CURLM_STATE_TOOFAST,
    CURLM_STATE_DONE,
    CURLM_STATE_COMPLETED,
    CURLM_STATE_MSGSENT,
    CURLM_STATE_LAST
};

struct Curl_easy;
struct curltime
{
    long long tv_sec;
    int tv_usec;
};
struct Curl_llist_element
{
    void* ptr;
    Curl_llist_element* prev;
    Curl_llist_element* next;
};
struct Curl_llist
{
    Curl_llist_element* head;               // 0x00
    Curl_llist_element* tail;               // 0x08
    void (*dtor)(void* user, void* elem);   // 0x10
    size_t size;                            // 0x18
};
struct dynbuf
{
    char* bufr;
    size_t leng;
    size_t allc;
    size_t toobig;
};
struct Curl_handler
{
    char pad00[0x10];
    CURLcode (*do_it)(Curl_easy* data, bool* done);         // 0x10
    void* done;                                             // 0x18
    CURLcode (*do_more)(Curl_easy* data, int* completep);   // 0x20
    CURLcode (*connect_it)(Curl_easy* data, bool* done);    // 0x28
    CURLcode (*connecting)(Curl_easy* data, bool* done);    // 0x30
    CURLcode (*doing)(Curl_easy* data, bool* done);         // 0x38
    char pad40[0x3C];
    unsigned int protocol;                  // 0x7C
    unsigned int family;                    // 0x80
    unsigned int flags;                     // 0x84
};
struct http_connect_state
{
    char pad00[0x30];
    int tunnel_state;                       // 0x30
};
struct ConnectBits
{
    bool tcpconnect[2];                     // 0x3A0
    bool proxy_ssl_connected[2];            // 0x3A2
    bool httpproxy;                         // 0x3A4
    bool socksproxy;                        // 0x3A5
    bool proxy_user_passwd;                 // 0x3A6
    bool tunnel_proxy;                      // 0x3A7
    bool proxy_connect_closed;              // 0x3A8
    bool close;                             // 0x3A9
    bool reuse;                             // 0x3AA
    bool altused;                           // 0x3AB
    bool conn_to_host;                      // 0x3AC
    bool conn_to_port;                      // 0x3AD
    bool proxy;                             // 0x3AE
    bool user_passwd;                       // 0x3AF
    bool ipv6_ip;                           // 0x3B0
    bool ipv6;                              // 0x3B1
    bool do_more;                           // 0x3B2
    bool protoconnstart;                    // 0x3B3
    char pad3B4[5];
    bool multiplex;                         // 0x3B9
    char pad3BA[4];
    bool doh;                               // 0x3BE
};
struct connectdata
{
    Curl_easy* data;                        // 0x000
    char pad008[0x68];
    void* dns_entry;                        // 0x070
    char pad078[0x30];
    char* host_name;                        // 0x0A8
    char pad0B0[0x28];
    char* conn_to_host_name;                // 0x0D8
    char pad0E0[0x50];
    char* http_proxy_host_name;             // 0x130
    char pad138[0xC];
    int http_proxy_proxytype;               // 0x144
    char pad148[0x10];
    int port;                               // 0x158
    char pad15C[0x244];
    ConnectBits bits;                       // 0x3A0
    char pad3BF[0x29];
    const Curl_handler* handler;            // 0x3E8
    const Curl_handler* given;              // 0x3F0
    char pad3F8[0x10];
    curl_socket_t sockfd;                   // 0x408
    curl_socket_t writesockfd;              // 0x410
    char pad418[0x60];
    Curl_llist easyq;                       // 0x478
    char pad498[0x328];
    http_connect_state* connect_state;      // 0x7C0
};
struct Curl_multi
{
    int magic;                              // 0x000
    Curl_easy* easyp;                       // 0x008
    Curl_easy* easylp;                      // 0x010
    int num_easy;                           // 0x018
    int num_alive;                          // 0x01C
    Curl_llist msglist;                     // 0x020
    Curl_llist pending;                     // 0x040
    char pad060[0x129];
    bool recheckstate;                      // 0x189
};
struct CURLMsg
{
    int msg;                                // 0x00
    Curl_easy* easy_handle;                 // 0x08
    union
    {
        void* whatever;
        CURLcode result;
    } data;                                 // 0x10
};
struct Curl_message
{
    Curl_llist_element list;                // 0x00
    CURLMsg extmsg;                         // 0x18
};
struct SingleRequest
{
    curl_off_t size;                        // 0x0F0
    curl_off_t maxdownload;                 // 0x0F8
    curl_off_t bytecount;                   // 0x100
    char pad018[0x90];
    char* location;                         // 0x198
    char* newurl;                           // 0x1A0
    char pad0B8[0x30];
};
typedef int (*multidone_func)(Curl_easy* easy, CURLcode result);
struct Curl_easy
{
    unsigned int magic;                     // 0x000
    Curl_easy* next;                        // 0x008
    Curl_easy* prev;                        // 0x010
    connectdata* conn;                      // 0x018
    Curl_llist_element connect_queue;       // 0x020
    Curl_llist_element conn_queue;          // 0x038
    CURLMstate mstate;                      // 0x050
    CURLcode result;                        // 0x054
    Curl_message msg;                       // 0x058
    char pad088[0x50];
    Curl_multi* multi;                      // 0x0D8
    char pad0E0[0x10];
    SingleRequest req;                      // 0x0F0
    char pad1D8[0x120];
    int set_timeout;                        // 0x2F8
    int set_connecttimeout;                 // 0x2FC
    char pad300[0x28];
    curl_off_t set_max_send_speed;          // 0x328
    curl_off_t set_max_recv_speed;          // 0x330
    char pad338[0x3CC];
    int set_buffer_size;                    // 0x704
    char pad708[0x398];
    multidone_func set_fmultidone;          // 0xAA0
    char padAA8[0x40];
    bool set_connect_only;                  // 0xAE8
    char padAE9[0xF];
    bool set_haproxyprotocol;               // 0xAF8
    char padAF9[0x57];
    curl_off_t progress_downloaded;         // 0xB50
    curl_off_t progress_uploaded;           // 0xB58
    char padB60[0x68];
    curltime progress_t_startsingle;        // 0xBC8
    char padBD8[0x20];
    curltime progress_ul_limit_start;       // 0xBF8
    curl_off_t progress_ul_limit_size;      // 0xC08
    curltime progress_dl_limit_start;       // 0xC10
    curl_off_t progress_dl_limit_size;      // 0xC20
    char padC28[0xE0];
    char* state_buffer;                     // 0xD08
    char padD10[0x130];
    void* state_async_dns;                  // 0xE40
    char padE48[0x18];
    bool state_async_done;                  // 0xE60
    char padE61[0x41D];
    bool state_previouslypending;           // 0x127E
    char pad127F[0x21];
    long info_request_size;                 // 0x12A0
    char pad12A4[0x2C];
    char info_conn_primary_ip[0x30];        // 0x12D0
    long info_conn_primary_port;            // 0x1300
    char info_conn_local_ip[0x30];          // 0x1304
    long info_conn_local_port;              // 0x1334
};

typedef void* (*curl_malloc_callback)(size_t);
typedef void (*curl_free_callback)(void*);
extern curl_malloc_callback gpfn_00000001418A8548;   // 0x00000001418A8548
extern curl_free_callback gpfn_00000001418A86E8;   // 0x00000001418A86E8
#define Curl_cmalloc gpfn_00000001418A8548
#define Curl_cfree gpfn_00000001418A86E8

#define Curl_timeleft sub_0000000140B07390
timediff_t sub_0000000140B07390(Curl_easy* data, curltime* nowp, bool duringconnect);   // 0x0000000140B07390
#define Curl_failf sub_0000000140B06B50
void sub_0000000140B06B50(Curl_easy* data, const char* fmt, ...);   // 0x0000000140B06B50
#define Curl_infof sub_0000000140B06A00
void sub_0000000140B06A00(Curl_easy* data, const char* fmt, ...);   // 0x0000000140B06A00
// iblis: differs this is the library's own prototype
#define multi_done sub_0000000140AFCD40
CURLcode sub_0000000140AFCD40(Curl_easy* data, CURLcode status, bool premature);   // 0x0000000140AFCD40
// iblis: differs this is the library's own prototype
#define Curl_pretransfer sub_0000000140B18DA0
CURLcode sub_0000000140B18DA0(Curl_easy* data);   // 0x0000000140B18DA0
#define Curl_pgrsTime sub_0000000140B1E7C0
curltime sub_0000000140B1E7C0(Curl_easy* data, int timer);   // 0x0000000140B1E7C0
// iblis: differs this is the library's own prototype
#define Curl_free_request_state sub_0000000140B0E090
void sub_0000000140B0E090(Curl_easy* data);   // 0x0000000140B0E090
// iblis: differs this is the library's own prototype
#define create_conn sub_0000000140B0FFC0
CURLcode sub_0000000140B0FFC0(Curl_easy* data, connectdata** in_connect, bool* async);   // 0x0000000140B0FFC0
#define Curl_setup_conn sub_0000000140B10E70
CURLcode sub_0000000140B10E70(Curl_easy* data, bool* protocol_done);   // 0x0000000140B10E70
#define Curl_conncache_remove_conn sub_0000000140B15580
void sub_0000000140B15580(Curl_easy* data, connectdata* conn, bool lock);   // 0x0000000140B15580
// iblis: differs this is the library's own prototype
#define Curl_disconnect sub_0000000140B0C370
CURLcode sub_0000000140B0C370(Curl_easy* data, connectdata* conn, bool dead_connection);   // 0x0000000140B0C370
// iblis: differs this is the library's own prototype
#define Curl_fetch_addr sub_0000000140B1CD80
void* sub_0000000140B1CD80(Curl_easy* data, const char* hostname, int port);   // 0x0000000140B1CD80
// iblis: differs this is the library's own prototype
#define Curl_doh_is_resolved sub_0000000140B345F0
// noalias: link-time code generation knows that these four keep no address of their arguments
__declspec(noalias) CURLcode sub_0000000140B345F0(Curl_easy* data, void** dns);   // 0x0000000140B345F0
#define Curl_resolver_is_resolved sub_0000000140B13C40
__declspec(noalias) CURLcode sub_0000000140B13C40(Curl_easy* data, void** dns);   // 0x0000000140B13C40
#define singlesocket sub_0000000140AFF860
CURLMcode sub_0000000140AFF860(Curl_multi* multi, Curl_easy* data);   // 0x0000000140AFF860
// iblis: differs this is the library's own prototype
#define Curl_proxy_connect sub_0000000140B15E60
CURLcode sub_0000000140B15E60(Curl_easy* data);   // 0x0000000140B15E60
#define Curl_pgrsUpdate sub_0000000140B1F2B0
int sub_0000000140B1F2B0(Curl_easy* data);   // 0x0000000140B1F2B0
// iblis: differs this is the library's own prototype
#define Curl_is_connected sub_0000000140B08020
CURLcode sub_0000000140B08020(Curl_easy* data, connectdata* conn, int sockindex, bool* connected);   // 0x0000000140B08020
#define Curl_speedcheck sub_0000000140B25290
CURLcode sub_0000000140B25290(Curl_easy* data, curltime now);   // 0x0000000140B25290
#define Curl_ratelimit sub_0000000140B1EB20
void sub_0000000140B1EB20(Curl_easy* data, curltime now);   // 0x0000000140B1EB20
// iblis: differs this is the library's own prototype
#define Curl_readwrite sub_0000000140B18930
__declspec(noalias) CURLcode sub_0000000140B18930(connectdata* conn, Curl_easy* data, bool* done, bool* comeback);   // 0x0000000140B18930
#define Curl_retry_request sub_0000000140B19470
__declspec(noalias) CURLcode sub_0000000140B19470(Curl_easy* data, char** url);   // 0x0000000140B19470
#define Curl_follow sub_0000000140B19040
CURLcode sub_0000000140B19040(Curl_easy* data, char* newurl, followtype type);   // 0x0000000140B19040
#define Curl_init_CONNECT sub_0000000140B18D80
void sub_0000000140B18D80(Curl_easy* data);   // 0x0000000140B18D80
// iblis: differs this is the library's own prototype
#define Curl_connect_free sub_0000000140B16F60
void sub_0000000140B16F60(Curl_easy* data);   // 0x0000000140B16F60
// iblis: differs this is the library's own prototype
#define before_perform sub_0000000140AFC440
void sub_0000000140AFC440(Curl_easy* data);   // 0x0000000140AFC440
#define init_completed sub_0000000140AFC530
void sub_0000000140AFC530(Curl_easy* data);   // 0x0000000140AFC530
// iblis: differs this is the library's own prototype
#define Curl_llist_remove sub_0000000140B19870
void sub_0000000140B19870(Curl_llist* list, Curl_llist_element* e, void* user);   // 0x0000000140B19870
// iblis: differs this is the library's own prototype
#define Curl_llist_insert_next sub_0000000140B197F0
// Curl_llist_insert_next with its verified body, so that the compiler knows which registers it leaves alone
// 0x0000000140B197F0
static __declspec(noinline) void sub_0000000140B197F0(Curl_llist* list, Curl_llist_element* e, const void* p, Curl_llist_element* ne)
{
    ne->ptr = (void*)p;
    if (list->size == 0)
    {
        list->head = ne;
        list->head->prev = 0;
        list->head->next = 0;
        list->tail = ne;
    }
    else
    {
        ne->next = e ? e->next : list->head;
        ne->prev = e;
        if (!e)
        {
            list->head->prev = ne;
            list->head = ne;
        }
        else if (e->next)
        {
            e->next->prev = ne;
        }
        else
        {
            list->tail = ne;
        }
        if (e)
            e->next = ne;
    }
    ++list->size;
}
#define Curl_expire sub_0000000140B00530
void sub_0000000140B00530(Curl_easy* data, timediff_t milli, int id);   // 0x0000000140B00530
// iblis: differs this is the library's own prototype
#define curl_msnprintf sub_0000000140B1C750
int sub_0000000140B1C750(char* buffer, size_t maxlength, const char* format, ...);   // 0x0000000140B1C750
#define dyn_nappend sub_0000000140B066F0
CURLcode sub_0000000140B066F0(dynbuf* s, const void* mem, size_t len);   // 0x0000000140B066F0
// iblis: differs this is the library's own prototype
#define Curl_buffer_send sub_0000000140B20820
CURLcode sub_0000000140B20820(dynbuf* in, Curl_easy* data, long* bytes_written, size_t included_body_bytes);   // 0x0000000140B20820
#define Curl_ssl_connect_nonblocking sub_0000000140B11820
CURLcode sub_0000000140B11820(Curl_easy* data, connectdata* conn, int sockindex, bool* done);   // 0x0000000140B11820
// iblis: differs this is the library's own prototype

typedef void (*init_multistate_func)(Curl_easy* data);
// 0x00000001415C1E10
static const init_multistate_func g_00000001415C1E10[CURLM_STATE_LAST] = {
    0,
    0,
    Curl_init_CONNECT,
    0,
    0,
    0,
    0,
    0,
    Curl_connect_free,
    0,
    0,
    0,
    before_perform,
    0,
    0,
    init_completed,
    0
};
#define finit g_00000001415C1E10   // mstate's table of functions that run when a state begins

static __forceinline void multistate(Curl_easy* data, CURLMstate state)
{
    CURLMstate oldstate = data->mstate;
    if (oldstate == state)
        return;
    data->mstate = state;
    if (state == CURLM_STATE_COMPLETED)
        data->multi->num_alive--;
    if (finit[state])
        finit[state](data);
}

static __forceinline timediff_t Curl_timediff(curltime newer, curltime older)
{
    timediff_t diff = (timediff_t)newer.tv_sec - older.tv_sec;
    if (diff >= (TIMEDIFF_T_MAX / 1000))
        return TIMEDIFF_T_MAX;
    else if (diff <= (TIMEDIFF_T_MIN / 1000))
        return TIMEDIFF_T_MIN;
    return diff * 1000 + (newer.tv_usec - older.tv_usec) / 1000;
}

static __forceinline void Curl_conncontrol(connectdata* conn, int ctrl)
{
    bool closeit = (ctrl == CONNCTRL_CONNECTION) ||
        ((ctrl == CONNCTRL_STREAM) && !(conn->handler->flags & PROTOPT_STREAM));
    if ((ctrl == CONNCTRL_STREAM) && (conn->handler->flags & PROTOPT_STREAM))
        ;
    else if (closeit != conn->bits.close)
    {
        conn->bits.close = closeit;
    }
}
#define streamclose(x, y) Curl_conncontrol(x, CONNCTRL_STREAM)
#define connclose(x, y) Curl_conncontrol(x, CONNCTRL_CONNECTION)
#define connkeep(x, y) Curl_conncontrol(x, CONNCTRL_KEEP)

static __forceinline bool multi_ischanged(Curl_multi* multi, bool clear)
{
    bool retval = multi->recheckstate;
    if (clear)
        multi->recheckstate = false;
    return retval;
}

static __forceinline void process_pending_handles(Curl_multi* multi)
{
    Curl_llist_element* e = multi->pending.head;
    if (e)
    {
        Curl_easy* data = (Curl_easy*)e->ptr;
        multistate(data, CURLM_STATE_CONNECT);
        Curl_llist_remove(&multi->pending, e, 0);
        Curl_expire(data, 0, EXPIRE_RUN_NOW);
        data->state_previouslypending = true;
    }
}

static __forceinline CURLMcode multi_addmsg(Curl_multi* multi, Curl_message* msg)
{
    Curl_llist_insert_next(&multi->msglist, multi->msglist.tail, msg, &msg->list);
    return CURLM_OK;
}

static __forceinline void Curl_detach_connnection(Curl_easy* data)
{
    connectdata* conn = data->conn;
    if (conn)
        Curl_llist_remove(&conn->easyq, &data->conn_queue, 0);
    data->conn = 0;
}

static __forceinline CURLcode Curl_connect(Curl_easy* data, bool* asyncp, bool* protocol_done)
{
    CURLcode result;
    connectdata* conn;

    *asyncp = false;
    Curl_free_request_state(data);
    memset(&data->req, 0, sizeof(SingleRequest));
    data->req.maxdownload = -1;

    result = create_conn(data, &conn, asyncp);

    if (!result)
    {
        if (conn->easyq.size > 1)
            *protocol_done = true;
        else if (!*asyncp)
        {
            result = Curl_setup_conn(data, protocol_done);
        }
    }

    if (result == CURLE_NO_CONNECTION_AVAILABLE)
    {
        return result;
    }
    else if (result && conn)
    {
        Curl_detach_connnection(data);
        Curl_conncache_remove_conn(data, conn, true);
        Curl_disconnect(data, conn, true);
    }
    return result;
}

static __forceinline CURLcode Curl_resolv_check(Curl_easy* data, void** dns)
{
    if (data->conn->bits.doh)
        return Curl_doh_is_resolved(data, dns);
    return Curl_resolver_is_resolved(data, dns);
}

static __forceinline CURLcode Curl_once_resolved(Curl_easy* data, bool* protocol_done)
{
    CURLcode result;
    connectdata* conn = data->conn;

    if (data->state_async_dns)
    {
        conn->dns_entry = data->state_async_dns;
        data->state_async_dns = 0;
    }
    result = Curl_setup_conn(data, protocol_done);
    if (result)
    {
        Curl_detach_connnection(data);
        Curl_conncache_remove_conn(data, conn, true);
        Curl_disconnect(data, conn, true);
    }
    return result;
}

static __forceinline bool Curl_connect_complete(connectdata* conn)
{
    return !conn->connect_state || (conn->connect_state->tunnel_state == TUNNEL_COMPLETE);
}
static __forceinline bool Curl_connect_ongoing(connectdata* conn)
{
    return conn->connect_state && (conn->connect_state->tunnel_state != TUNNEL_COMPLETE);
}

#define CONNECT_FIRSTSOCKET_PROXY_SSL() \
    (conn->http_proxy_proxytype == CURLPROXY_HTTPS && !conn->bits.proxy_ssl_connected[FIRSTSOCKET])

static __forceinline void Curl_dyn_init(dynbuf* s, size_t toobig)
{
    s->bufr = 0;
    s->leng = 0;
    s->allc = 0;
    s->toobig = toobig;
}
static __forceinline CURLcode Curl_dyn_add(dynbuf* s, const char* str)
{
    size_t n = strlen(str);
    return dyn_nappend(s, str, n);
}

static __forceinline CURLcode add_haproxy_protocol_header(Curl_easy* data)
{
    char proxy_header[128];
    dynbuf req;
    CURLcode result;
    char tcp_version[5];

    if (data->conn->bits.ipv6)
    {
        strcpy(tcp_version, "TCP6");
    }
    else
    {
        strcpy(tcp_version, "TCP4");
    }

    curl_msnprintf(proxy_header, sizeof(proxy_header), "PROXY %s %s %s %li %li\r\n", tcp_version,
        data->info_conn_local_ip, data->info_conn_primary_ip, data->info_conn_local_port, data->info_conn_primary_port);

    Curl_dyn_init(&req, DYN_HAXPROXY);
    result = Curl_dyn_add(&req, proxy_header);
    if (result)
        return result;

    result = Curl_buffer_send(&req, data, &data->info_request_size, 0);
    return result;
}

static __forceinline CURLcode https_connecting(Curl_easy* data, bool* done)
{
    CURLcode result;
    connectdata* conn = data->conn;
    result = Curl_ssl_connect_nonblocking(data, conn, FIRSTSOCKET, done);
    if (result)
        connclose(conn, "Failed HTTPS connection");
    return result;
}

static __forceinline CURLcode Curl_http_connect(Curl_easy* data, bool* done)
{
    CURLcode result;
    connectdata* conn = data->conn;

    connkeep(conn, "HTTP default");

    result = Curl_proxy_connect(data);
    if (result)
        return result;

    if (conn->bits.proxy_connect_closed)
        return CURLE_OK;

    if (CONNECT_FIRSTSOCKET_PROXY_SSL())
        return CURLE_OK;

    if (Curl_connect_ongoing(conn))
        return CURLE_OK;

    if (data->set_haproxyprotocol)
    {
        result = add_haproxy_protocol_header(data);
        if (result)
            return result;
    }

    if (conn->given->protocol & CURLPROTO_HTTPS)
    {
        result = https_connecting(data, done);
        if (result)
            return result;
    }
    else
        *done = true;

    return CURLE_OK;
}

static __forceinline CURLcode multi_do(Curl_easy* data, bool* done)
{
    CURLcode result = CURLE_OK;
    connectdata* conn = data->conn;
    if (conn->handler->do_it)
        result = conn->handler->do_it(data, done);
    return result;
}

static __forceinline CURLcode multi_do_more(Curl_easy* data, int* complete)
{
    CURLcode result = CURLE_OK;
    connectdata* conn = data->conn;
    *complete = 0;
    if (conn->handler->do_more)
        result = conn->handler->do_more(data, complete);
    return result;
}

static __forceinline CURLcode protocol_connecting(Curl_easy* data, bool* done)
{
    CURLcode result = CURLE_OK;
    connectdata* conn = data->conn;
    if (conn && conn->handler->connecting)
    {
        *done = false;
        result = conn->handler->connecting(data, done);
    }
    else
        *done = true;
    return result;
}

static __forceinline CURLcode protocol_doing(Curl_easy* data, bool* done)
{
    CURLcode result = CURLE_OK;
    connectdata* conn = data->conn;
    if (conn && conn->handler->doing)
    {
        *done = false;
        result = conn->handler->doing(data, done);
    }
    else
        *done = true;
    return result;
}

static __forceinline CURLcode protocol_connect(Curl_easy* data, bool* protocol_done)
{
    CURLcode result = CURLE_OK;
    connectdata* conn = data->conn;

    *protocol_done = false;

    if (conn->bits.tcpconnect[FIRSTSOCKET] && conn->bits.protoconnstart)
    {
        if (!conn->handler->connecting)
            *protocol_done = true;
        return CURLE_OK;
    }

    if (!conn->bits.protoconnstart)
    {
        result = Curl_proxy_connect(data);
        if (result)
            return result;

        if (CONNECT_FIRSTSOCKET_PROXY_SSL())
            return CURLE_OK;

        if (conn->bits.tunnel_proxy && conn->bits.httpproxy && Curl_connect_ongoing(conn))
            return CURLE_OK;

        if (conn->handler->connect_it)
        {
            result = conn->handler->connect_it(data, protocol_done);
        }
        else
            *protocol_done = true;

        if (!result)
            conn->bits.protoconnstart = true;
    }
    return result;
}

static __forceinline timediff_t Curl_pgrsLimitWaitTime(curl_off_t cursize, curl_off_t startsize, curl_off_t limit,
    curltime start, curltime now)
{
    curl_off_t size = cursize - startsize;
    timediff_t minimum;
    timediff_t actual;

    if (!limit || !size)
        return 0;

    if (size < CURL_OFF_T_MAX / 1000)
        minimum = (timediff_t)(1000LL * size / limit);
    else
    {
        minimum = (timediff_t)(size / limit);
        if (minimum < TIMEDIFF_T_MAX / 1000)
            minimum *= 1000;
        else
            minimum = TIMEDIFF_T_MAX;
    }

    actual = Curl_timediff(now, start);

    if (actual < minimum)
    {
        return (minimum - actual);
    }
    return 0;
}

// 0x0000000140AFDB90
CURLMcode sub_0000000140AFDB90(Curl_multi* multi, curltime* nowp, Curl_easy* data)
{
    Curl_message* msg = 0;
    bool connected;
    bool async;
    bool protocol_connected = false;
    bool dophase_done = false;
    bool done = false;
    CURLMcode rc;
    CURLcode result = CURLE_OK;
    timediff_t timeout_ms;
    timediff_t recv_timeout_ms;
    timediff_t send_timeout_ms;
    int control;

    if (!(data && data->magic == CURLEASY_MAGIC_NUMBER))
        return CURLM_BAD_EASY_HANDLE;

    do
    {
        bool stream_error = false;
        rc = CURLM_OK;

        if (multi_ischanged(multi, true))
        {
            process_pending_handles(multi);
        }

        if (data->mstate > CURLM_STATE_CONNECT && data->mstate < CURLM_STATE_COMPLETED)
        {
            if (!data->conn)
                return CURLM_INTERNAL_ERROR;
            data->conn->data = data;
        }

        if (data->conn && (data->mstate >= CURLM_STATE_CONNECT && data->mstate < CURLM_STATE_COMPLETED))
        {
            timeout_ms = Curl_timeleft(data, nowp, (data->mstate <= CURLM_STATE_DO) ? true : false);

            if (timeout_ms < 0)
            {
                if (data->mstate == CURLM_STATE_WAITRESOLVE)
                    Curl_failf(data, "Resolving timed out after %I64d milliseconds",
                        Curl_timediff(*nowp, data->progress_t_startsingle));
                else if (data->mstate == CURLM_STATE_WAITCONNECT)
                    Curl_failf(data, "Connection timed out after %I64d milliseconds",
                        Curl_timediff(*nowp, data->progress_t_startsingle));
                else
                {
                    SingleRequest* k = &data->req;
                    if (k->size != -1)
                    {
                        Curl_failf(data, "Operation timed out after %I64d milliseconds with %I64d out of %I64d bytes received",
                            Curl_timediff(*nowp, data->progress_t_startsingle), k->bytecount, k->size);
                    }
                    else
                    {
                        Curl_failf(data, "Operation timed out after %I64d milliseconds with %I64d bytes received",
                            Curl_timediff(*nowp, data->progress_t_startsingle), k->bytecount);
                    }
                }

                if (data->mstate > CURLM_STATE_DO)
                {
                    streamclose(data->conn, "Disconnected with pending data");
                    stream_error = true;
                }
                result = CURLE_OPERATION_TIMEDOUT;
                (void)multi_done(data, result, true);
                goto statemachine_end;
            }
        }

        switch (data->mstate)
        {
        case CURLM_STATE_INIT:
            result = Curl_pretransfer(data);

            if (!result)
            {
                multistate(data, CURLM_STATE_CONNECT);
                *nowp = Curl_pgrsTime(data, TIMER_STARTOP);
                rc = CURLM_CALL_MULTI_PERFORM;
            }
            break;

        case CURLM_STATE_CONNECT_PEND:
            break;

        case CURLM_STATE_CONNECT:
            if (!data->state_buffer)
            {
                data->state_buffer = (char*)Curl_cmalloc(data->set_buffer_size + 1);
                if (!data->state_buffer)
                {
                    result = CURLE_OUT_OF_MEMORY;
                    break;
                }
            }

            *nowp = Curl_pgrsTime(data, TIMER_STARTSINGLE);
            if (data->set_timeout)
                Curl_expire(data, data->set_timeout, EXPIRE_TIMEOUT);

            if (data->set_connecttimeout)
                Curl_expire(data, data->set_connecttimeout, EXPIRE_CONNECTTIMEOUT);

            result = Curl_connect(data, &async, &protocol_connected);
            if (CURLE_NO_CONNECTION_AVAILABLE == result)
            {
                multistate(data, CURLM_STATE_CONNECT_PEND);

                Curl_llist_insert_next(&multi->pending, multi->pending.tail, data, &data->connect_queue);
                result = CURLE_OK;
                break;
            }
            else if (data->state_previouslypending)
            {
                Curl_infof(data, "Transfer was pending, now try another\n");
                process_pending_handles(data->multi);
            }

            if (!result)
            {
                if (async)
                    multistate(data, CURLM_STATE_WAITRESOLVE);
                else
                {
                    rc = CURLM_CALL_MULTI_PERFORM;

                    if (protocol_connected)
                        multistate(data, CURLM_STATE_DO);
                    else
                    {
                        if (Curl_connect_ongoing(data->conn))
                            multistate(data, CURLM_STATE_WAITPROXYCONNECT);
                        else
                            multistate(data, CURLM_STATE_WAITCONNECT);
                    }
                }
            }
            break;

        case CURLM_STATE_WAITRESOLVE:
        {
            void* dns = 0;
            connectdata* conn = data->conn;
            const char* hostname;

            if (conn->bits.httpproxy)
                hostname = conn->http_proxy_host_name;
            else if (conn->bits.conn_to_host)
                hostname = conn->conn_to_host_name;
            else
                hostname = conn->host_name;

            dns = Curl_fetch_addr(data, hostname, (int)conn->port);

            if (dns)
            {
                data->state_async_dns = dns;
                data->state_async_done = true;
                result = CURLE_OK;
                Curl_infof(data, "Hostname '%s' was found in DNS cache\n", hostname);
            }

            if (!dns)
                result = Curl_resolv_check(data, &dns);

            singlesocket(multi, data);

            if (dns)
            {
                result = Curl_once_resolved(data, &protocol_connected);

                if (result)
                    data->conn = 0;
                else
                {
                    rc = CURLM_CALL_MULTI_PERFORM;
                    if (protocol_connected)
                        multistate(data, CURLM_STATE_DO);
                    else
                    {
                        if (Curl_connect_ongoing(data->conn))
                            multistate(data, CURLM_STATE_WAITPROXYCONNECT);
                        else
                            multistate(data, CURLM_STATE_WAITCONNECT);
                    }
                }
            }

            if (result)
            {
                stream_error = true;
                break;
            }
        }
        break;

        case CURLM_STATE_WAITPROXYCONNECT:
            result = Curl_http_connect(data, &protocol_connected);

            if (data->conn->bits.proxy_connect_closed)
            {
                rc = CURLM_CALL_MULTI_PERFORM;
                result = CURLE_OK;
                multi_done(data, CURLE_OK, false);
                multistate(data, CURLM_STATE_CONNECT);
            }
            else if (!result)
            {
                if ((data->conn->http_proxy_proxytype != CURLPROXY_HTTPS || data->conn->bits.proxy_ssl_connected[FIRSTSOCKET]) &&
                    Curl_connect_complete(data->conn))
                {
                    rc = CURLM_CALL_MULTI_PERFORM;
                    multistate(data, CURLM_STATE_SENDPROTOCONNECT);
                }
            }
            else
                stream_error = true;
            break;

        case CURLM_STATE_WAITCONNECT:
            result = Curl_is_connected(data, data->conn, FIRSTSOCKET, &connected);
            if (connected && !result)
            {
                if ((data->conn->http_proxy_proxytype == CURLPROXY_HTTPS && !data->conn->bits.proxy_ssl_connected[FIRSTSOCKET]) ||
                    Curl_connect_ongoing(data->conn))
                {
                    multistate(data, CURLM_STATE_WAITPROXYCONNECT);
                    break;
                }
                rc = CURLM_CALL_MULTI_PERFORM;
                multistate(data, data->conn->bits.tunnel_proxy ? CURLM_STATE_WAITPROXYCONNECT : CURLM_STATE_SENDPROTOCONNECT);
            }
            else if (result)
            {
                multi_done(data, result, true);
                stream_error = true;
                break;
            }
            break;

        case CURLM_STATE_SENDPROTOCONNECT:
            result = protocol_connect(data, &protocol_connected);
            if (!result && !protocol_connected)
                multistate(data, CURLM_STATE_PROTOCONNECT);
            else if (!result)
            {
                multistate(data, CURLM_STATE_DO);
                rc = CURLM_CALL_MULTI_PERFORM;
            }
            else
            {
                multi_done(data, result, true);
                stream_error = true;
            }
            break;

        case CURLM_STATE_PROTOCONNECT:
            result = protocol_connecting(data, &protocol_connected);
            if (!result && protocol_connected)
            {
                multistate(data, CURLM_STATE_DO);
                rc = CURLM_CALL_MULTI_PERFORM;
            }
            else if (result)
            {
                multi_done(data, result, true);
                stream_error = true;
            }
            break;

        case CURLM_STATE_DO:
            if (data->set_connect_only)
            {
                connkeep(data->conn, "CONNECT_ONLY");
                multistate(data, CURLM_STATE_DONE);
                result = CURLE_OK;
                rc = CURLM_CALL_MULTI_PERFORM;
            }
            else
            {
                result = multi_do(data, &dophase_done);

                if (!result)
                {
                    if (!dophase_done)
                    {
                        multistate(data, CURLM_STATE_DOING);
                        rc = CURLM_OK;
                    }
                    else if (data->conn->bits.do_more)
                    {
                        multistate(data, CURLM_STATE_DO_MORE);
                        rc = CURLM_OK;
                    }
                    else
                    {
                        multistate(data, CURLM_STATE_DO_DONE);
                        rc = CURLM_CALL_MULTI_PERFORM;
                    }
                }
                else if ((CURLE_SEND_ERROR == result) && data->conn->bits.reuse)
                {
                    char* newurl = 0;
                    followtype follow = FOLLOW_NONE;
                    CURLcode drc;

                    drc = Curl_retry_request(data, &newurl);
                    if (drc)
                    {
                        result = drc;
                        stream_error = true;
                    }

                    drc = multi_done(data, result, false);

                    if (newurl)
                    {
                        if (!drc || (drc == CURLE_SEND_ERROR))
                        {
                            follow = FOLLOW_RETRY;
                            drc = Curl_follow(data, newurl, follow);
                            if (!drc)
                            {
                                multistate(data, CURLM_STATE_CONNECT);
                                rc = CURLM_CALL_MULTI_PERFORM;
                                result = CURLE_OK;
                            }
                            else
                            {
                                result = drc;
                            }
                        }
                        else
                        {
                            result = drc;
                        }
                    }
                    else
                    {
                        stream_error = true;
                    }
                    Curl_cfree(newurl);
                }
                else
                {
                    if (data->conn)
                        multi_done(data, result, false);
                    stream_error = true;
                }
            }
            break;

        case CURLM_STATE_DOING:
            result = protocol_doing(data, &dophase_done);
            if (!result)
            {
                if (dophase_done)
                {
                    multistate(data, data->conn->bits.do_more ? CURLM_STATE_DO_MORE : CURLM_STATE_DO_DONE);
                    rc = CURLM_CALL_MULTI_PERFORM;
                }
            }
            else
            {
                multi_done(data, result, false);
                stream_error = true;
            }
            break;

        case CURLM_STATE_DO_MORE:
            result = multi_do_more(data, &control);

            if (!result)
            {
                if (control)
                {
                    multistate(data, control == 1 ? CURLM_STATE_DO_DONE : CURLM_STATE_DOING);
                    rc = CURLM_CALL_MULTI_PERFORM;
                }
                else
                    rc = CURLM_OK;
            }
            else
            {
                multi_done(data, result, false);
                stream_error = true;
            }
            break;

        case CURLM_STATE_DO_DONE:
            if (data->conn->bits.multiplex)
                process_pending_handles(multi);

            if ((data->conn->sockfd != CURL_SOCKET_BAD) || (data->conn->writesockfd != CURL_SOCKET_BAD))
                multistate(data, CURLM_STATE_PERFORM);
            else
                multistate(data, CURLM_STATE_DONE);
            rc = CURLM_CALL_MULTI_PERFORM;
            break;

        case CURLM_STATE_TOOFAST:
            if (Curl_pgrsUpdate(data))
                result = CURLE_ABORTED_BY_CALLBACK;
            else
                result = Curl_speedcheck(data, *nowp);

            if (result)
            {
                if (!(data->conn->handler->flags & PROTOPT_DUAL) && result != CURLE_HTTP2_STREAM)
                    streamclose(data->conn, "Transfer returned error");

                multi_done(data, result, true);
            }
            else
            {
                send_timeout_ms = 0;
                if (data->set_max_send_speed > 0)
                    send_timeout_ms = Curl_pgrsLimitWaitTime(data->progress_uploaded, data->progress_ul_limit_size,
                        data->set_max_send_speed, data->progress_ul_limit_start, *nowp);

                recv_timeout_ms = 0;
                if (data->set_max_recv_speed > 0)
                    recv_timeout_ms = Curl_pgrsLimitWaitTime(data->progress_downloaded, data->progress_dl_limit_size,
                        data->set_max_recv_speed, data->progress_dl_limit_start, *nowp);

                if (!send_timeout_ms && !recv_timeout_ms)
                {
                    multistate(data, CURLM_STATE_PERFORM);
                    Curl_ratelimit(data, *nowp);
                }
                else if (send_timeout_ms >= recv_timeout_ms)
                    Curl_expire(data, send_timeout_ms, EXPIRE_TOOFAST);
                else
                    Curl_expire(data, recv_timeout_ms, EXPIRE_TOOFAST);
            }
            break;

        case CURLM_STATE_PERFORM:
        {
            char* newurl = 0;
            bool retry = false;
            bool comeback = false;

            send_timeout_ms = 0;
            if (data->set_max_send_speed > 0)
                send_timeout_ms = Curl_pgrsLimitWaitTime(data->progress_uploaded, data->progress_ul_limit_size,
                    data->set_max_send_speed, data->progress_ul_limit_start, *nowp);

            recv_timeout_ms = 0;
            if (data->set_max_recv_speed > 0)
                recv_timeout_ms = Curl_pgrsLimitWaitTime(data->progress_downloaded, data->progress_dl_limit_size,
                    data->set_max_recv_speed, data->progress_dl_limit_start, *nowp);

            if (send_timeout_ms || recv_timeout_ms)
            {
                Curl_ratelimit(data, *nowp);
                multistate(data, CURLM_STATE_TOOFAST);
                Curl_expire(data, send_timeout_ms >= recv_timeout_ms ? send_timeout_ms : recv_timeout_ms, EXPIRE_TOOFAST);
                break;
            }

            result = Curl_readwrite(data->conn, data, &done, &comeback);

            if (done || (result == CURLE_RECV_ERROR))
            {
                CURLcode ret = Curl_retry_request(data, &newurl);
                if (!ret)
                    retry = (newurl) ? true : false;
                else if (!result)
                    result = ret;

                if (retry)
                {
                    result = CURLE_OK;
                    done = true;
                }
            }
            else if ((CURLE_HTTP2_STREAM == result) && Curl_h2_http_1_1_error(data))
            {
                CURLcode ret = Curl_retry_request(data, &newurl);
                if (!ret)
                {
                    retry = true;
                    result = CURLE_OK;
                    done = true;
                }
                else
                    result = ret;
            }

            if (result)
            {
                if (!(data->conn->handler->flags & PROTOPT_DUAL) && result != CURLE_HTTP2_STREAM)
                    streamclose(data->conn, "Transfer returned error");

                multi_done(data, result, true);
            }
            else if (done)
            {
                if (data->req.newurl || retry)
                {
                    followtype follow = FOLLOW_NONE;
                    if (!retry)
                    {
                        Curl_cfree(newurl);
                        newurl = data->req.newurl;
                        data->req.newurl = 0;
                        follow = FOLLOW_REDIR;
                    }
                    else
                        follow = FOLLOW_RETRY;
                    (void)multi_done(data, CURLE_OK, false);
                    result = Curl_follow(data, newurl, follow);
                    if (!result)
                    {
                        multistate(data, CURLM_STATE_CONNECT);
                        rc = CURLM_CALL_MULTI_PERFORM;
                    }
                    Curl_cfree(newurl);
                }
                else
                {
                    if (data->req.location)
                    {
                        Curl_cfree(newurl);
                        newurl = data->req.location;
                        data->req.location = 0;
                        result = Curl_follow(data, newurl, FOLLOW_FAKE);
                        Curl_cfree(newurl);
                        if (result)
                        {
                            stream_error = true;
                            result = multi_done(data, result, true);
                        }
                    }

                    if (!result)
                    {
                        multistate(data, CURLM_STATE_DONE);
                        rc = CURLM_CALL_MULTI_PERFORM;
                    }
                }
            }
            else if (comeback)
            {
                Curl_expire(data, 0, EXPIRE_RUN_NOW);
                rc = CURLM_OK;
            }
            break;
        }

        case CURLM_STATE_DONE:
            rc = CURLM_CALL_MULTI_PERFORM;

            if (data->conn)
            {
                CURLcode res;

                if (data->conn->bits.multiplex)
                    process_pending_handles(multi);

                res = multi_done(data, result, false);

                if (!result)
                    result = res;
            }

            multistate(data, CURLM_STATE_COMPLETED);
            break;

        case CURLM_STATE_COMPLETED:
            break;

        case CURLM_STATE_MSGSENT:
            data->result = result;
            return CURLM_OK;

        default:
            return CURLM_INTERNAL_ERROR;
        }
    statemachine_end:

        if (data->mstate < CURLM_STATE_COMPLETED)
        {
            if (result)
            {
                process_pending_handles(multi);

                if (data->conn)
                {
                    if (stream_error)
                    {
                        bool dead_connection = result == CURLE_OPERATION_TIMEDOUT;
                        connectdata* conn = data->conn;

                        Curl_detach_connnection(data);
                        Curl_conncache_remove_conn(data, conn, true);
                        Curl_disconnect(data, conn, dead_connection);
                    }
                }

                multistate(data, CURLM_STATE_COMPLETED);
                rc = CURLM_CALL_MULTI_PERFORM;
            }
            else if (data->conn && Curl_pgrsUpdate(data))
            {
                result = CURLE_ABORTED_BY_CALLBACK;
                streamclose(data->conn, "Aborted by callback");

                multistate(data, (data->mstate < CURLM_STATE_DONE) ? CURLM_STATE_DONE : CURLM_STATE_COMPLETED);
                rc = CURLM_CALL_MULTI_PERFORM;
            }
        }

        if (CURLM_STATE_COMPLETED == data->mstate)
        {
            if (data->set_fmultidone)
            {
                data->set_fmultidone(data, result);
            }
            else
            {
                msg = &data->msg;

                msg->extmsg.msg = CURLMSG_DONE;
                msg->extmsg.easy_handle = data;
                msg->extmsg.data.result = result;

                rc = multi_addmsg(multi, msg);
            }
            multistate(data, CURLM_STATE_MSGSENT);
        }
    } while ((rc == CURLM_CALL_MULTI_PERFORM) || multi_ischanged(multi, false));

    data->result = result;
    return rc;
}
