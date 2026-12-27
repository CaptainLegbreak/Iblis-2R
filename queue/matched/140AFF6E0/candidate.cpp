// iblis: lang:c
#define WIN32_LEAN_AND_MEAN 1
#define NOMINMAX 1
#define SECURITY_WIN32 1
#define _WIN32_WINNT 0x0601
#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <ws2tcpip.h>
#include <stdio.h>
#include <sys/types.h>
#include <time.h>
#include <tchar.h>
#include <assert.h>
#include <io.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <malloc.h>
#include <fcntl.h>
#include <stdbool.h>
#include <security.h>
#include <rpc.h>
#include <schnlsp.h>

typedef struct Link_140B19870 Link_140B19870;
struct Link_140B19870;
typedef struct List_140B19870 List_140B19870;
struct List_140B19870;
typedef struct Object_1436A8AA0 Object_1436A8AA0;
struct Object_1436A8AA0;
struct Object_1436A8AA0
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
    char _unk0x10[0x8];
    unsigned long long n18;             // 0x18
};
void sub_0000000140B19870(List_140B19870*, Link_140B19870*, void*);   // 0x0000000140B19870
static __forceinline void sub_00000001436A8AA0(Object_1436A8AA0* pArg1, void* pArg2)
{
    if (pArg1)
    {
        while (pArg1->n18 > 0)
        {
            sub_0000000140B19870((List_140B19870*)pArg1, (Link_140B19870*)pArg1->p08, pArg2);
        }
    }
}
typedef struct Object_143683E80 Object_143683E80;
struct Object_143683E80;
struct Object_143683E80
{
    unsigned char n00;                      // 0x00
};
void sub_0000000140B19E60(void*);   // 0x0000000140B19E60
static __forceinline void sub_0000000143683E80(Object_143683E80* pArg1)
{
    if (pArg1)
        sub_0000000140B19E60(&pArg1->n00);
}
typedef int curl_socklen_t;
typedef __int64 curl_off_t;
typedef struct Curl_easy CURL;
typedef SOCKET curl_socket_t;
typedef enum {
  CURLSSLBACKEND_NONE = 0,
  CURLSSLBACKEND_OPENSSL = 1,
  CURLSSLBACKEND_GNUTLS = 2,
  CURLSSLBACKEND_NSS = 3,
  CURLSSLBACKEND_OBSOLETE4 = 4,
  CURLSSLBACKEND_GSKIT = 5,
  CURLSSLBACKEND_POLARSSL = 6,
  CURLSSLBACKEND_WOLFSSL = 7,
  CURLSSLBACKEND_SCHANNEL = 8,
  CURLSSLBACKEND_SECURETRANSPORT = 9,
  CURLSSLBACKEND_AXTLS = 10,
  CURLSSLBACKEND_MBEDTLS = 11,
  CURLSSLBACKEND_MESALINK = 12,
  CURLSSLBACKEND_BEARSSL = 13
} curl_sslbackend;
struct curl_httppost {
  struct curl_httppost *next;
  char *name;
  long namelength;
  char *contents;
  long contentslength;
  char *buffer;
  long bufferlength;
  char *contenttype;
  struct curl_slist *contentheader;
  struct curl_httppost *more;
  long flags;
  char *showfilename;
  void *userp;
  curl_off_t contentlen;
};
typedef int (*curl_progress_callback)(void *clientp,
                                      double dltotal,
                                      double dlnow,
                                      double ultotal,
                                      double ulnow);
typedef int (*curl_xferinfo_callback)(void *clientp,
                                      curl_off_t dltotal,
                                      curl_off_t dlnow,
                                      curl_off_t ultotal,
                                      curl_off_t ulnow);
typedef size_t (*curl_write_callback)(char *buffer,
                                      size_t size,
                                      size_t nitems,
                                      void *outstream);
typedef int (*curl_resolver_start_callback)(void *resolver_state,
                                            void *reserved, void *userdata);
typedef long (*curl_chunk_bgn_callback)(const void *transfer_info,
                                        void *ptr,
                                        int remains);
typedef long (*curl_chunk_end_callback)(void *ptr);
typedef int (*curl_fnmatch_callback)(void *ptr,
                                     const char *pattern,
                                     const char *string);
typedef int (*curl_seek_callback)(void *instream,
                                  curl_off_t offset,
                                  int origin);
typedef size_t (*curl_read_callback)(char *buffer,
                                      size_t size,
                                      size_t nitems,
                                      void *instream);
typedef int (*curl_trailer_callback)(struct curl_slist **list,
                                      void *userdata);
typedef enum {
  CURLSOCKTYPE_IPCXN,
  CURLSOCKTYPE_ACCEPT,
  CURLSOCKTYPE_LAST
} curlsocktype;
typedef int (*curl_sockopt_callback)(void *clientp,
                                     curl_socket_t curlfd,
                                     curlsocktype purpose);
struct curl_sockaddr {
  int family;
  int socktype;
  int protocol;
  unsigned int addrlen;
  struct sockaddr addr;
};
typedef curl_socket_t
(*curl_opensocket_callback)(void *clientp,
                            curlsocktype purpose,
                            struct curl_sockaddr *address);
typedef int
(*curl_closesocket_callback)(void *clientp, curl_socket_t item);
typedef enum {
  CURLIOE_OK,
  CURLIOE_UNKNOWNCMD,
  CURLIOE_FAILRESTART,
  CURLIOE_LAST
} curlioerr;
typedef curlioerr (*curl_ioctl_callback)(CURL *handle,
                                         int cmd,
                                         void *clientp);
typedef void (*curl_free_callback)(void *ptr);
typedef enum {
  CURLINFO_TEXT = 0,
  CURLINFO_HEADER_IN,
  CURLINFO_HEADER_OUT,
  CURLINFO_DATA_IN,
  CURLINFO_DATA_OUT,
  CURLINFO_SSL_DATA_IN,
  CURLINFO_SSL_DATA_OUT,
  CURLINFO_END
} curl_infotype;
typedef int (*curl_debug_callback)
       (CURL *handle,
        curl_infotype type,
        char *data,
        size_t size,
        void *userptr);
typedef enum {
  CURLE_OK = 0,
  CURLE_UNSUPPORTED_PROTOCOL,
  CURLE_FAILED_INIT,
  CURLE_URL_MALFORMAT,
  CURLE_NOT_BUILT_IN,
  CURLE_COULDNT_RESOLVE_PROXY,
  CURLE_COULDNT_RESOLVE_HOST,
  CURLE_COULDNT_CONNECT,
  CURLE_WEIRD_SERVER_REPLY,
  CURLE_REMOTE_ACCESS_DENIED,
  CURLE_FTP_ACCEPT_FAILED,
  CURLE_FTP_WEIRD_PASS_REPLY,
  CURLE_FTP_ACCEPT_TIMEOUT,
  CURLE_FTP_WEIRD_PASV_REPLY,
  CURLE_FTP_WEIRD_227_FORMAT,
  CURLE_FTP_CANT_GET_HOST,
  CURLE_HTTP2,
  CURLE_FTP_COULDNT_SET_TYPE,
  CURLE_PARTIAL_FILE,
  CURLE_FTP_COULDNT_RETR_FILE,
  CURLE_OBSOLETE20,
  CURLE_QUOTE_ERROR,
  CURLE_HTTP_RETURNED_ERROR,
  CURLE_WRITE_ERROR,
  CURLE_OBSOLETE24,
  CURLE_UPLOAD_FAILED,
  CURLE_READ_ERROR,
  CURLE_OUT_OF_MEMORY,
  CURLE_OPERATION_TIMEDOUT,
  CURLE_OBSOLETE29,
  CURLE_FTP_PORT_FAILED,
  CURLE_FTP_COULDNT_USE_REST,
  CURLE_OBSOLETE32,
  CURLE_RANGE_ERROR,
  CURLE_HTTP_POST_ERROR,
  CURLE_SSL_CONNECT_ERROR,
  CURLE_BAD_DOWNLOAD_RESUME,
  CURLE_FILE_COULDNT_READ_FILE,
  CURLE_LDAP_CANNOT_BIND,
  CURLE_LDAP_SEARCH_FAILED,
  CURLE_OBSOLETE40,
  CURLE_FUNCTION_NOT_FOUND,
  CURLE_ABORTED_BY_CALLBACK,
  CURLE_BAD_FUNCTION_ARGUMENT,
  CURLE_OBSOLETE44,
  CURLE_INTERFACE_FAILED,
  CURLE_OBSOLETE46,
  CURLE_TOO_MANY_REDIRECTS,
  CURLE_UNKNOWN_OPTION,
  CURLE_TELNET_OPTION_SYNTAX,
  CURLE_OBSOLETE50,
  CURLE_OBSOLETE51,
  CURLE_GOT_NOTHING,
  CURLE_SSL_ENGINE_NOTFOUND,
  CURLE_SSL_ENGINE_SETFAILED,
  CURLE_SEND_ERROR,
  CURLE_RECV_ERROR,
  CURLE_OBSOLETE57,
  CURLE_SSL_CERTPROBLEM,
  CURLE_SSL_CIPHER,
  CURLE_PEER_FAILED_VERIFICATION,
  CURLE_BAD_CONTENT_ENCODING,
  CURLE_LDAP_INVALID_URL,
  CURLE_FILESIZE_EXCEEDED,
  CURLE_USE_SSL_FAILED,
  CURLE_SEND_FAIL_REWIND,
  CURLE_SSL_ENGINE_INITFAILED,
  CURLE_LOGIN_DENIED,
  CURLE_TFTP_NOTFOUND,
  CURLE_TFTP_PERM,
  CURLE_REMOTE_DISK_FULL,
  CURLE_TFTP_ILLEGAL,
  CURLE_TFTP_UNKNOWNID,
  CURLE_REMOTE_FILE_EXISTS,
  CURLE_TFTP_NOSUCHUSER,
  CURLE_CONV_FAILED,
  CURLE_CONV_REQD,
  CURLE_SSL_CACERT_BADFILE,
  CURLE_REMOTE_FILE_NOT_FOUND,
  CURLE_SSH,
  CURLE_SSL_SHUTDOWN_FAILED,
  CURLE_AGAIN,
  CURLE_SSL_CRL_BADFILE,
  CURLE_SSL_ISSUER_ERROR,
  CURLE_FTP_PRET_FAILED,
  CURLE_RTSP_CSEQ_ERROR,
  CURLE_RTSP_SESSION_ERROR,
  CURLE_FTP_BAD_FILE_LIST,
  CURLE_CHUNK_FAILED,
  CURLE_NO_CONNECTION_AVAILABLE,
  CURLE_SSL_PINNEDPUBKEYNOTMATCH,
  CURLE_SSL_INVALIDCERTSTATUS,
  CURLE_HTTP2_STREAM,
  CURLE_RECURSIVE_API_CALL,
  CURLE_AUTH_ERROR,
  CURLE_HTTP3,
  CURLE_QUIC_CONNECT_ERROR,
  CURLE_PROXY,
  CURL_LAST
} CURLcode;
typedef enum {
  CURLPX_OK,
  CURLPX_BAD_ADDRESS_TYPE,
  CURLPX_BAD_VERSION,
  CURLPX_CLOSED,
  CURLPX_GSSAPI,
  CURLPX_GSSAPI_PERMSG,
  CURLPX_GSSAPI_PROTECTION,
  CURLPX_IDENTD,
  CURLPX_IDENTD_DIFFER,
  CURLPX_LONG_HOSTNAME,
  CURLPX_LONG_PASSWD,
  CURLPX_LONG_USER,
  CURLPX_NO_AUTH,
  CURLPX_RECV_ADDRESS,
  CURLPX_RECV_AUTH,
  CURLPX_RECV_CONNECT,
  CURLPX_RECV_REQACK,
  CURLPX_REPLY_ADDRESS_TYPE_NOT_SUPPORTED,
  CURLPX_REPLY_COMMAND_NOT_SUPPORTED,
  CURLPX_REPLY_CONNECTION_REFUSED,
  CURLPX_REPLY_GENERAL_SERVER_FAILURE,
  CURLPX_REPLY_HOST_UNREACHABLE,
  CURLPX_REPLY_NETWORK_UNREACHABLE,
  CURLPX_REPLY_NOT_ALLOWED,
  CURLPX_REPLY_TTL_EXPIRED,
  CURLPX_REPLY_UNASSIGNED,
  CURLPX_REQUEST_FAILED,
  CURLPX_RESOLVE_HOST,
  CURLPX_SEND_AUTH,
  CURLPX_SEND_CONNECT,
  CURLPX_SEND_REQUEST,
  CURLPX_UNKNOWN_FAIL,
  CURLPX_UNKNOWN_MODE,
  CURLPX_USER_REJECTED,
  CURLPX_LAST
} CURLproxycode;
typedef CURLcode (*curl_conv_callback)(char *buffer, size_t length);
typedef CURLcode (*curl_ssl_ctx_callback)(CURL *curl,
                                          void *ssl_ctx,
                                          void *userptr);
typedef enum {
  CURLPROXY_HTTP = 0,
  CURLPROXY_HTTP_1_0 = 1,
  CURLPROXY_HTTPS = 2,
  CURLPROXY_SOCKS4 = 4,
  CURLPROXY_SOCKS5 = 5,
  CURLPROXY_SOCKS4A = 6,
  CURLPROXY_SOCKS5_HOSTNAME = 7
} curl_proxytype;
enum curl_khtype {
  CURLKHTYPE_UNKNOWN,
  CURLKHTYPE_RSA1,
  CURLKHTYPE_RSA,
  CURLKHTYPE_DSS,
  CURLKHTYPE_ECDSA,
  CURLKHTYPE_ED25519
};
struct curl_khkey {
  const char *key;
  size_t len;
  enum curl_khtype keytype;
};
enum curl_khmatch {
  CURLKHMATCH_OK,
  CURLKHMATCH_MISMATCH,
  CURLKHMATCH_MISSING,
  CURLKHMATCH_LAST
};
typedef int
  (*curl_sshkeycallback) (CURL *easy,
                          const struct curl_khkey *knownkey,
                          const struct curl_khkey *foundkey,
                          enum curl_khmatch,
                          void *clientp);
typedef enum {
  CURLUSESSL_NONE,
  CURLUSESSL_TRY,
  CURLUSESSL_CONTROL,
  CURLUSESSL_ALL,
  CURLUSESSL_LAST
} curl_usessl;
enum CURL_NETRC_OPTION {
  CURL_NETRC_IGNORED,
  CURL_NETRC_OPTIONAL,
  CURL_NETRC_REQUIRED,
  CURL_NETRC_LAST
};
typedef enum {
  CURL_TIMECOND_NONE,
  CURL_TIMECOND_IFMODSINCE,
  CURL_TIMECOND_IFUNMODSINCE,
  CURL_TIMECOND_LASTMOD,
  CURL_TIMECOND_LAST
} curl_TimeCond;
typedef struct curl_mime curl_mime;
typedef struct curl_mimepart curl_mimepart;
struct curl_slist {
  char *data;
  struct curl_slist *next;
};
struct curl_certinfo {
  int num_of_certs;
  struct curl_slist **certinfo;
};
struct curl_tlssessioninfo {
  curl_sslbackend backend;
  void *internals;
};
typedef enum {
  CURL_LOCK_DATA_NONE = 0,
  CURL_LOCK_DATA_SHARE,
  CURL_LOCK_DATA_COOKIE,
  CURL_LOCK_DATA_DNS,
  CURL_LOCK_DATA_SSL_SESSION,
  CURL_LOCK_DATA_CONNECT,
  CURL_LOCK_DATA_PSL,
  CURL_LOCK_DATA_LAST
} curl_lock_data;
typedef enum {
  CURL_LOCK_ACCESS_NONE = 0,
  CURL_LOCK_ACCESS_SHARED = 1,
  CURL_LOCK_ACCESS_SINGLE = 2,
  CURL_LOCK_ACCESS_LAST
} curl_lock_access;
typedef void (*curl_lock_function)(CURL *handle,
                                   curl_lock_data data,
                                   curl_lock_access locktype,
                                   void *userptr);
typedef void (*curl_unlock_function)(CURL *handle,
                                     curl_lock_data data,
                                     void *userptr);
struct curl_blob {
  void *data;
  size_t len;
  unsigned int flags;
};
typedef struct Curl_multi CURLM;
typedef enum {
  CURLM_CALL_MULTI_PERFORM = -1,
  CURLM_OK,
  CURLM_BAD_HANDLE,
  CURLM_BAD_EASY_HANDLE,
  CURLM_OUT_OF_MEMORY,
  CURLM_INTERNAL_ERROR,
  CURLM_BAD_SOCKET,
  CURLM_UNKNOWN_OPTION,
  CURLM_ADDED_ALREADY,
  CURLM_RECURSIVE_API_CALL,
  CURLM_WAKEUP_FAILURE,
  CURLM_BAD_FUNCTION_ARGUMENT,
  CURLM_LAST
} CURLMcode;
typedef enum {
  CURLMSG_NONE,
  CURLMSG_DONE,
  CURLMSG_LAST
} CURLMSG;
struct CURLMsg {
  CURLMSG msg;
  CURL *easy_handle;
  union {
    void *whatever;
    CURLcode result;
  } data;
};
typedef struct CURLMsg CURLMsg;
typedef int (*curl_socket_callback)(CURL *easy,
                                    curl_socket_t s,
                                    int what,
                                    void *userp,
                                    void *socketp);
typedef int (*curl_multi_timer_callback)(CURLM *multi,
                                         long timeout_ms,
                                         void *userp);
struct curl_pushheaders;
typedef int (*curl_push_callback)(CURL *parent,
                                  CURL *easy,
                                  size_t num_headers,
                                  struct curl_pushheaders *headers,
                                  void *userp);
typedef struct Curl_URL CURLU;
struct Cookie {
  struct Cookie *next;
  char *name;
  char *value;
  char *path;
  char *spath;
  char *domain;
  curl_off_t expires;
  char *expirestr;
  char *version;
  char *maxage;
  _Bool tailmatch;
  _Bool secure;
  _Bool livecookie;
  _Bool httponly;
  int creationtime;
  unsigned char prefix;
};
struct CookieInfo {
  struct Cookie *cookies[256];
  char *filename;
  long numcookies;
  _Bool running;
  _Bool newsession;
  int lastct;
};
struct Curl_easy;
typedef curl_off_t timediff_t;
struct curltime {
  time_t tv_sec;
  int tv_usec;
};
struct connectdata;
typedef enum {
  CHUNK_HEX,
  CHUNK_LF,
  CHUNK_DATA,
  CHUNK_POSTLF,
  CHUNK_STOP,
  CHUNK_TRAILER,
  CHUNK_TRAILER_CR,
  CHUNK_TRAILER_POSTCR
} ChunkyState;
struct Curl_chunker {
  curl_off_t datasize;
  ChunkyState state;
  unsigned char hexindex;
  char hexbuffer[ (8 * 2) + 1];
};
typedef void (*Curl_llist_dtor)(void *, void *);
struct Curl_llist_element {
  void *ptr;
  struct Curl_llist_element *prev;
  struct Curl_llist_element *next;
};
struct Curl_llist {
  struct Curl_llist_element *head;
  struct Curl_llist_element *tail;
  Curl_llist_dtor dtor;
  size_t size;
};
static __forceinline void Curl_llist_destroy_c1(struct Curl_llist * a0, void * a1) { sub_00000001436A8AA0(a0, a1); }
typedef size_t (*hash_function) (void *key,
                                 size_t key_length,
                                 size_t slots_num);
typedef size_t (*comp_function) (void *key1,
                                 size_t key1_len,
                                 void *key2,
                                 size_t key2_len);
typedef void (*Curl_hash_dtor)(void *);
struct Curl_hash {
  struct Curl_llist *table;
  hash_function hash_func;
  comp_function comp_func;
  Curl_hash_dtor dtor;
  int slots;
  size_t size;
};
struct Curl_addrinfo {
  int ai_flags;
  int ai_family;
  int ai_socktype;
  int ai_protocol;
  curl_socklen_t ai_addrlen;
  char *ai_canonname;
  struct sockaddr *ai_addr;
  struct Curl_addrinfo *ai_next;
};
struct Curl_dns_entry;
struct Curl_dns_entry {
  struct Curl_addrinfo *addr;
  time_t timestamp;
  long inuse;
};
void Curl_hostcache_clean(struct Curl_easy *data, struct Curl_hash *hash);   // 0x0000000140B1D770
struct Curl_tree {
  struct Curl_tree *smaller;
  struct Curl_tree *larger;
  struct Curl_tree *samen;
  struct Curl_tree *samep;
  struct curltime key;
  void *payload;
};
struct dynbuf {
  char *bufr;
  size_t leng;
  size_t allc;
  size_t toobig;
};
typedef __int64 (Curl_send)(struct Curl_easy *data,
                            int sockindex,
                            const void *buf,
                            size_t len,
                            CURLcode *err);
typedef __int64 (Curl_recv)(struct Curl_easy *data,
                            int sockindex,
                            char *buf,
                            size_t len,
                            CURLcode *err);
enum mimekind {
  MIMEKIND_NONE = 0,
  MIMEKIND_DATA,
  MIMEKIND_FILE,
  MIMEKIND_CALLBACK,
  MIMEKIND_MULTIPART,
  MIMEKIND_LAST
};
enum mimestate {
  MIMESTATE_BEGIN,
  MIMESTATE_CURLHEADERS,
  MIMESTATE_USERHEADERS,
  MIMESTATE_EOH,
  MIMESTATE_BODY,
  MIMESTATE_BOUNDARY1,
  MIMESTATE_BOUNDARY2,
  MIMESTATE_CONTENT,
  MIMESTATE_END,
  MIMESTATE_LAST
};
struct mime_encoder {
  const char * name;
  size_t (*encodefunc)(char *buffer, size_t size, _Bool ateof,
                               curl_mimepart *part);
  curl_off_t (*sizefunc)(curl_mimepart *part);
};
struct mime_encoder_state {
  size_t pos;
  size_t bufbeg;
  size_t bufend;
  char buf[256];
};
struct mime_state {
  enum mimestate state;
  void *ptr;
  curl_off_t offset;
};
struct curl_mime {
  struct Curl_easy *easy;
  curl_mimepart *parent;
  curl_mimepart *firstpart;
  curl_mimepart *lastpart;
  char boundary[(24 + 16 + 1)];
  struct mime_state state;
};
struct curl_mimepart {
  struct Curl_easy *easy;
  curl_mime *parent;
  curl_mimepart *nextpart;
  enum mimekind kind;
  unsigned int flags;
  char *data;
  curl_read_callback readfunc;
  curl_seek_callback seekfunc;
  curl_free_callback freefunc;
  void *arg;
  FILE *fp;
  struct curl_slist *curlheaders;
  struct curl_slist *userheaders;
  char *mimetype;
  char *filename;
  char *name;
  curl_off_t datasize;
  struct mime_state state;
  const struct mime_encoder *encoder;
  struct mime_encoder_state encstate;
  size_t lastreadstatus;
};
typedef enum {
  FTPTRANSFER_BODY,
  FTPTRANSFER_INFO,
  FTPTRANSFER_NONE,
  FTPTRANSFER_LAST
} curl_pp_transfer;
struct pingpong {
  char *cache;
  size_t cache_size;
  size_t nread_resp;
  char *linestart_resp;
  _Bool pending_resp;
  char *sendthis;
  size_t sendleft;
  size_t sendsize;
  struct curltime response;
  timediff_t response_time;
  struct dynbuf sendbuf;
  CURLcode (*statemachine)(struct Curl_easy *data, struct connectdata *conn);
  _Bool (*endofresp)(struct Curl_easy *data, struct connectdata *conn,
                    char *ptr, size_t len, int *code);
};
typedef enum {
  SASL_STOP,
  SASL_PLAIN,
  SASL_LOGIN,
  SASL_LOGIN_PASSWD,
  SASL_EXTERNAL,
  SASL_CRAMMD5,
  SASL_DIGESTMD5,
  SASL_DIGESTMD5_RESP,
  SASL_NTLM,
  SASL_NTLM_TYPE2MSG,
  SASL_GSSAPI,
  SASL_GSSAPI_TOKEN,
  SASL_GSSAPI_NO_DATA,
  SASL_OAUTH2,
  SASL_OAUTH2_RESP,
  SASL_CANCEL,
  SASL_FINAL
} saslstate;
struct SASLproto {
  const char *service;
  int contcode;
  int finalcode;
  size_t maxirlen;
  CURLcode (*sendauth)(struct Curl_easy *data,
                       struct connectdata *conn,
                       const char *mech, const char *ir);
  CURLcode (*sendcont)(struct Curl_easy *data,
                       struct connectdata *conn, const char *contauth);
  void (*getmessage)(char *buffer, char **outptr);
};
struct SASL {
  const struct SASLproto *params;
  saslstate state;
  unsigned int authmechs;
  unsigned int prefmech;
  unsigned int authused;
  _Bool resetprefs;
  _Bool mutual_auth;
  _Bool force_ir;
};
typedef enum {
  IMAP_STOP,
  IMAP_SERVERGREET,
  IMAP_CAPABILITY,
  IMAP_STARTTLS,
  IMAP_UPGRADETLS,
  IMAP_AUTHENTICATE,
  IMAP_LOGIN,
  IMAP_LIST,
  IMAP_SELECT,
  IMAP_FETCH,
  IMAP_FETCH_FINAL,
  IMAP_APPEND,
  IMAP_APPEND_FINAL,
  IMAP_SEARCH,
  IMAP_LOGOUT,
  IMAP_LAST
} imapstate;
struct IMAP {
  curl_pp_transfer transfer;
  char *mailbox;
  char *uidvalidity;
  char *uid;
  char *mindex;
  char *section;
  char *partial;
  char *query;
  char *custom;
  char *custom_params;
};
struct imap_conn {
  struct pingpong pp;
  imapstate state;
  _Bool ssldone;
  _Bool preauth;
  struct SASL sasl;
  unsigned int preftype;
  unsigned int cmdid;
  char resptag[5];
  _Bool tls_supported;
  _Bool login_disabled;
  _Bool ir_supported;
  char *mailbox;
  char *mailbox_uidvalidity;
  struct dynbuf dyn;
};
typedef enum {
  POP3_STOP,
  POP3_SERVERGREET,
  POP3_CAPA,
  POP3_STARTTLS,
  POP3_UPGRADETLS,
  POP3_AUTH,
  POP3_APOP,
  POP3_USER,
  POP3_PASS,
  POP3_COMMAND,
  POP3_QUIT,
  POP3_LAST
} pop3state;
struct POP3 {
  curl_pp_transfer transfer;
  char *id;
  char *custom;
};
struct pop3_conn {
  struct pingpong pp;
  pop3state state;
  _Bool ssldone;
  _Bool tls_supported;
  size_t eob;
  size_t strip;
  struct SASL sasl;
  unsigned int authtypes;
  unsigned int preftype;
  char *apoptimestamp;
};
typedef enum {
  SMTP_STOP,
  SMTP_SERVERGREET,
  SMTP_EHLO,
  SMTP_HELO,
  SMTP_STARTTLS,
  SMTP_UPGRADETLS,
  SMTP_AUTH,
  SMTP_COMMAND,
  SMTP_MAIL,
  SMTP_RCPT,
  SMTP_DATA,
  SMTP_POSTDATA,
  SMTP_QUIT,
  SMTP_LAST
} smtpstate;
struct SMTP {
  curl_pp_transfer transfer;
  char *custom;
  struct curl_slist *rcpt;
  _Bool rcpt_had_ok;
  _Bool trailing_crlf;
  int rcpt_last_error;
  size_t eob;
};
struct smtp_conn {
  struct pingpong pp;
  smtpstate state;
  _Bool ssldone;
  char *domain;
  struct SASL sasl;
  _Bool tls_supported;
  _Bool size_supported;
  _Bool utf8_supported;
  _Bool auth_supported;
};
typedef enum {
  FTP_STOP,
  FTP_WAIT220,
  FTP_AUTH,
  FTP_USER,
  FTP_PASS,
  FTP_ACCT,
  FTP_PBSZ,
  FTP_PROT,
  FTP_CCC,
  FTP_PWD,
  FTP_SYST,
  FTP_NAMEFMT,
  FTP_QUOTE,
  FTP_RETR_PREQUOTE,
  FTP_STOR_PREQUOTE,
  FTP_POSTQUOTE,
  FTP_CWD,
  FTP_MKD,
  FTP_MDTM,
  FTP_TYPE,
  FTP_LIST_TYPE,
  FTP_RETR_TYPE,
  FTP_STOR_TYPE,
  FTP_SIZE,
  FTP_RETR_SIZE,
  FTP_STOR_SIZE,
  FTP_REST,
  FTP_RETR_REST,
  FTP_PORT,
  FTP_PRET,
  FTP_PASV,
  FTP_LIST,
  FTP_RETR,
  FTP_STOR,
  FTP_QUIT,
  FTP_LAST
} ftpstate;
struct FTP {
  char *path;
  char *pathalloc;
  curl_pp_transfer transfer;
  curl_off_t downloadsize;
};
struct ftp_conn {
  struct pingpong pp;
  char *entrypath;
  char *file;
  char **dirs;
  int dirdepth;
  _Bool dont_check;
  _Bool ctl_valid;
  _Bool cwddone;
  int cwdcount;
  _Bool cwdfail;
  _Bool wait_data_conn;
  unsigned short newport;
  char *newhost;
  char *prevpath;
  char transfertype;
  int count1;
  int count2;
  int count3;
  ftpstate state;
  ftpstate state_saved;
  curl_off_t retr_size_saved;
  char *server_os;
  curl_off_t known_filesize;
};
struct FILEPROTO {
  char *path;
  char *freepath;
  int fd;
};
typedef enum {
  SSH_NO_STATE = -1,
  SSH_STOP = 0,
  SSH_INIT,
  SSH_S_STARTUP,
  SSH_HOSTKEY,
  SSH_AUTHLIST,
  SSH_AUTH_PKEY_INIT,
  SSH_AUTH_PKEY,
  SSH_AUTH_PASS_INIT,
  SSH_AUTH_PASS,
  SSH_AUTH_AGENT_INIT,
  SSH_AUTH_AGENT_LIST,
  SSH_AUTH_AGENT,
  SSH_AUTH_HOST_INIT,
  SSH_AUTH_HOST,
  SSH_AUTH_KEY_INIT,
  SSH_AUTH_KEY,
  SSH_AUTH_GSSAPI,
  SSH_AUTH_DONE,
  SSH_SFTP_INIT,
  SSH_SFTP_REALPATH,
  SSH_SFTP_QUOTE_INIT,
  SSH_SFTP_POSTQUOTE_INIT,
  SSH_SFTP_QUOTE,
  SSH_SFTP_NEXT_QUOTE,
  SSH_SFTP_QUOTE_STAT,
  SSH_SFTP_QUOTE_SETSTAT,
  SSH_SFTP_QUOTE_SYMLINK,
  SSH_SFTP_QUOTE_MKDIR,
  SSH_SFTP_QUOTE_RENAME,
  SSH_SFTP_QUOTE_RMDIR,
  SSH_SFTP_QUOTE_UNLINK,
  SSH_SFTP_QUOTE_STATVFS,
  SSH_SFTP_GETINFO,
  SSH_SFTP_FILETIME,
  SSH_SFTP_TRANS_INIT,
  SSH_SFTP_UPLOAD_INIT,
  SSH_SFTP_CREATE_DIRS_INIT,
  SSH_SFTP_CREATE_DIRS,
  SSH_SFTP_CREATE_DIRS_MKDIR,
  SSH_SFTP_READDIR_INIT,
  SSH_SFTP_READDIR,
  SSH_SFTP_READDIR_LINK,
  SSH_SFTP_READDIR_BOTTOM,
  SSH_SFTP_READDIR_DONE,
  SSH_SFTP_DOWNLOAD_INIT,
  SSH_SFTP_DOWNLOAD_STAT,
  SSH_SFTP_CLOSE,
  SSH_SFTP_SHUTDOWN,
  SSH_SCP_TRANS_INIT,
  SSH_SCP_UPLOAD_INIT,
  SSH_SCP_DOWNLOAD_INIT,
  SSH_SCP_DOWNLOAD,
  SSH_SCP_DONE,
  SSH_SCP_SEND_EOF,
  SSH_SCP_WAIT_EOF,
  SSH_SCP_WAIT_CLOSE,
  SSH_SCP_CHANNEL_FREE,
  SSH_SESSION_DISCONNECT,
  SSH_SESSION_FREE,
  SSH_QUIT,
  SSH_LAST
} sshstate;
struct SSHPROTO {
  char *path;
};
struct ssh_conn {
  const char *authlist;
  const char *passphrase;
  char *rsa_pub;
  char *rsa;
  _Bool authed;
  _Bool acceptfail;
  sshstate state;
  sshstate nextstate;
  CURLcode actualcode;
  struct curl_slist *quote_item;
  char *quote_path1;
  char *quote_path2;
  char *homedir;
  char *readdir_line;
  int secondCreateDirs;
  int orig_waitfor;
  char *slash_pos;
};
typedef enum {
  HTTPREQ_GET,
  HTTPREQ_POST,
  HTTPREQ_POST_FORM,
  HTTPREQ_POST_MIME,
  HTTPREQ_PUT,
  HTTPREQ_HEAD
} Curl_HttpReq;
struct HTTP {
  curl_mimepart *sendit;
  curl_off_t postsize;
  const char *postdata;
  const char *p_pragma;
  curl_mimepart form;
  struct back {
    curl_read_callback fread_func;
    void *fread_in;
    const char *postdata;
    curl_off_t postsize;
  } backup;
  enum {
    HTTPSEND_NADA,
    HTTPSEND_REQUEST,
    HTTPSEND_BODY,
    HTTPSEND_LAST
  } sending;
  struct dynbuf send_buffer;
};
struct http_conn {
  int unused;
};
struct rtsp_conn {
  char *rtp_buf;
  __int64 rtp_bufsize;
  int rtp_channel;
};
struct RTSP {
  struct HTTP http_wrapper;
  long CSeq_sent;
  long CSeq_recv;
};
enum smb_conn_state {
  SMB_NOT_CONNECTED = 0,
  SMB_CONNECTING,
  SMB_NEGOTIATE,
  SMB_SETUP,
  SMB_CONNECTED
};
struct smb_conn {
  enum smb_conn_state state;
  char *user;
  char *domain;
  char *share;
  unsigned char challenge[8];
  unsigned int session_key;
  unsigned short uid;
  char *recv_buf;
  size_t upload_size;
  size_t send_size;
  size_t sent;
  size_t got;
};
enum mqttstate {
  MQTT_FIRST,
  MQTT_REMAINING_LENGTH,
  MQTT_CONNACK,
  MQTT_SUBACK,
  MQTT_SUBACK_COMING,
  MQTT_PUBWAIT,
  MQTT_PUB_REMAIN,
  MQTT_NOSTATE
};
struct mqtt_conn {
  enum mqttstate state;
  enum mqttstate nextstate;
  unsigned int packetid;
};
struct MQTT {
  char *sendleftovers;
  size_t nsend;
  size_t npacket;
  unsigned char firstbyte;
  size_t remaining_length;
};
struct conncache {
  struct Curl_hash hash;
  size_t num_conn;
  long next_connection_id;
  struct curltime last_cleanup;
  struct Curl_easy *closure_handle;
};
struct connectbundle {
  int multiuse;
  size_t num_connections;
  struct Curl_llist conn_list;
};
static __forceinline void Curl_conncache_destroy_c2(struct conncache * a0) { sub_0000000143683E80(a0); }
void sub_0000000140B15D60(struct conncache *connc);   // 0x0000000140B15D60
struct Curl_message {
  struct Curl_llist_element list;
  struct CURLMsg extmsg;
};
typedef enum {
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
} CURLMstate;
struct Curl_multi {
  unsigned int magic;
  struct Curl_easy *easyp;
  struct Curl_easy *easylp;
  int num_easy;
  int num_alive;
  struct Curl_llist msglist;
  struct Curl_llist pending;
  curl_socket_callback socket_cb;
  void *socket_userp;
  curl_push_callback push_cb;
  void *push_userp;
  struct Curl_hash hostcache;
  struct Curl_tree *timetree;
  struct Curl_hash sockhash;
  struct conncache conn_cache;
  long maxconnects;
  long max_host_connections;
  long max_total_connections;
  curl_multi_timer_callback timer_cb;
  void *timer_userp;
  struct curltime timer_lastcall;
  unsigned int max_concurrent_streams;
  curl_socket_t wakeup_pair[2];
  _Bool multiplexing;
  _Bool recheckstate;
  _Bool in_callback;
  _Bool ipv6_works;
};
typedef enum {
  ssl_connect_1,
  ssl_connect_2,
  ssl_connect_2_reading,
  ssl_connect_2_writing,
  ssl_connect_3,
  ssl_connect_done
} ssl_connect_state;
typedef enum {
  ssl_connection_none,
  ssl_connection_negotiating,
  ssl_connection_complete
} ssl_connection_state;
struct ssl_backend_data;
struct ssl_connect_data {
  ssl_connection_state state;
  ssl_connect_state connecting_state;
  struct ssl_backend_data *backend;
  _Bool use;
};
struct ssl_primary_config {
  long version;
  long version_max;
  char *CApath;
  char *CAfile;
  char *clientcert;
  char *random_file;
  char *egdsocket;
  char *cipher_list;
  char *cipher_list13;
  char *pinned_key;
  struct curl_blob *cert_blob;
  char *curves;
  _Bool verifypeer;
  _Bool verifyhost;
  _Bool verifystatus;
  _Bool sessionid;
};
struct ssl_config_data {
  struct ssl_primary_config primary;
  long certverifyresult;
  char *CRLfile;
  char *issuercert;
  struct curl_blob *issuercert_blob;
  curl_ssl_ctx_callback fsslctx;
  void *fsslctxp;
  char *cert_type;
  char *key;
  struct curl_blob *key_blob;
  char *key_type;
  char *key_passwd;
  _Bool certinfo;
  _Bool falsestart;
  _Bool enable_beast;
  _Bool no_revoke;
  _Bool no_partialchain;
  _Bool revoke_best_effort;
  _Bool native_ca_store;
};
struct ssl_general_config {
  size_t max_ssl_sessions;
};
struct Curl_ssl_session {
  char *name;
  char *conn_to_host;
  const char *scheme;
  void *sessionid;
  size_t idsize;
  long age;
  int remote_port;
  int conn_to_port;
  struct ssl_primary_config ssl_config;
};
struct digestdata {
  BYTE *input_token;
  size_t input_token_len;
  CtxtHandle *http_context;
  char *user;
  char *passwd;
};
typedef enum {
  NTLMSTATE_NONE,
  NTLMSTATE_TYPE1,
  NTLMSTATE_TYPE2,
  NTLMSTATE_TYPE3,
  NTLMSTATE_LAST
} curlntlm;
typedef enum {
  GSS_AUTHNONE,
  GSS_AUTHRECV,
  GSS_AUTHSENT,
  GSS_AUTHDONE,
  GSS_AUTHSUCC
} curlnegotiate;
struct kerberos5data {
  CredHandle *credentials;
  CtxtHandle *context;
  TCHAR *spn;
  SEC_WINNT_AUTH_IDENTITY_A identity;
  SEC_WINNT_AUTH_IDENTITY_A *p_identity;
  size_t token_max;
  BYTE *output_token;
};
struct ntlmdata {
  CtxtHandle *sslContext;
  CredHandle *credentials;
  CtxtHandle *context;
  SEC_WINNT_AUTH_IDENTITY_A identity;
  SEC_WINNT_AUTH_IDENTITY_A *p_identity;
  size_t token_max;
  BYTE *output_token;
  BYTE *input_token;
  size_t input_token_len;
  TCHAR *spn;
};
struct negotiatedata {
  CtxtHandle *sslContext;
  DWORD status;
  CredHandle *credentials;
  CtxtHandle *context;
  SEC_WINNT_AUTH_IDENTITY_A identity;
  SEC_WINNT_AUTH_IDENTITY_A *p_identity;
  TCHAR *spn;
  size_t token_max;
  BYTE *output_token;
  size_t output_token_length;
  _Bool noauthpersist;
  _Bool havenoauthpersist;
  _Bool havenegdata;
  _Bool havemultiplerequests;
};
struct ConnectBits {
  _Bool tcpconnect[2];
  _Bool proxy_ssl_connected[2];
  _Bool httpproxy;
  _Bool socksproxy;
  _Bool proxy_user_passwd;
  _Bool tunnel_proxy;
  _Bool proxy_connect_closed;
  _Bool close;
  _Bool reuse;
  _Bool altused;
  _Bool conn_to_host;
  _Bool conn_to_port;
  _Bool proxy;
  _Bool user_passwd;
  _Bool ipv6_ip;
  _Bool ipv6;
  _Bool do_more;
  _Bool protoconnstart;
  _Bool retry;
  _Bool authneg;
  _Bool rewindaftersend;
  _Bool netrc;
  _Bool bound;
  _Bool multiplex;
  _Bool tcp_fastopen;
  _Bool tls_enable_npn;
  _Bool tls_enable_alpn;
  _Bool connect_only;
  _Bool doh;
  _Bool abstract_unix_socket;
  _Bool tls_upgraded;
  _Bool sock_accepted;
  _Bool parallel_connect;
};
struct hostname {
  char *rawalloc;
  char *encalloc;
  char *name;
  const char *dispname;
};
struct Curl_async {
  char *hostname;
  struct Curl_dns_entry *dns;
  struct thread_data *tdata;
  void *resolver;
  int port;
  int status;
  _Bool done;
};
enum expect100 {
  EXP100_SEND_DATA,
  EXP100_AWAITING_CONTINUE,
  EXP100_SENDING_REQUEST,
  EXP100_FAILED
};
enum upgrade101 {
  UPGR101_INIT,
  UPGR101_REQUESTED,
  UPGR101_RECEIVED,
  UPGR101_WORKING
};
enum doh_slots {
  DOH_PROBE_SLOT_IPADDR_V4 = 0,
  DOH_PROBE_SLOT_IPADDR_V6 = 1,
  DOH_PROBE_SLOTS
};
struct dnsprobe {
  CURL *easy;
  int dnstype;
  unsigned char dohbuffer[512];
  size_t dohlen;
  struct dynbuf serverdoh;
};
struct dohdata {
  struct curl_slist *headers;
  struct dnsprobe probe[DOH_PROBE_SLOTS];
  unsigned int pending;
  int port;
  const char *host;
};
struct SingleRequest {
  curl_off_t size;
  curl_off_t maxdownload;
  curl_off_t bytecount;
  curl_off_t writebytecount;
  curl_off_t headerbytecount;
  curl_off_t deductheadercount;
  curl_off_t pendingheader;
  struct curltime start;
  struct curltime now;
  enum {
    HEADER_NORMAL,
    HEADER_PARTHEADER,
    HEADER_ALLBAD
  } badheader;
  int headerline;
  char *str;
  curl_off_t offset;
  int httpcode;
  int keepon;
  struct curltime start100;
  enum expect100 exp100;
  enum upgrade101 upgr101;
  struct contenc_writer *writer_stack;
  time_t timeofdoc;
  long bodywrites;
  char *location;
  char *newurl;
  __int64 upload_present;
  char *upload_fromhere;
  union {
    struct FILEPROTO *file;
    struct FTP *ftp;
    struct HTTP *http;
    struct IMAP *imap;
    struct ldapreqinfo *ldap;
    struct MQTT *mqtt;
    struct POP3 *pop3;
    struct RTSP *rtsp;
    struct smb_request *smb;
    struct SMTP *smtp;
    struct SSHPROTO *ssh;
    struct TELNET *telnet;
  } p;
  struct dohdata *doh;
  _Bool header;
  _Bool content_range;
  _Bool upload_done;
  _Bool ignorebody;
  _Bool http_bodyless;
  _Bool chunk;
  _Bool upload_chunky;
  _Bool getheader;
  _Bool forbidchunk;
};
struct Curl_handler {
  const char *scheme;
  CURLcode (*setup_connection)(struct Curl_easy *data,
                               struct connectdata *conn);
  CURLcode (*do_it)(struct Curl_easy *data, _Bool *done);
  CURLcode (*done)(struct Curl_easy *, CURLcode, _Bool);
  CURLcode (*do_more)(struct Curl_easy *, int *);
  CURLcode (*connect_it)(struct Curl_easy *data, _Bool *done);
  CURLcode (*connecting)(struct Curl_easy *data, _Bool *done);
  CURLcode (*doing)(struct Curl_easy *data, _Bool *done);
  int (*proto_getsock)(struct Curl_easy *data,
                       struct connectdata *conn, curl_socket_t *socks);
  int (*doing_getsock)(struct Curl_easy *data,
                       struct connectdata *conn, curl_socket_t *socks);
  int (*domore_getsock)(struct Curl_easy *data,
                        struct connectdata *conn, curl_socket_t *socks);
  int (*perform_getsock)(struct Curl_easy *data,
                         struct connectdata *conn, curl_socket_t *socks);
  CURLcode (*disconnect)(struct Curl_easy *, struct connectdata *,
                         _Bool dead_connection);
  CURLcode (*readwrite)(struct Curl_easy *data, struct connectdata *conn,
                        __int64 *nread, _Bool *readmore);
  unsigned int (*connection_check)(struct Curl_easy *data,
                                   struct connectdata *conn,
                                   unsigned int checks_to_perform);
  int defport;
  unsigned int protocol;
  unsigned int family;
  unsigned int flags;
};
struct postponed_data {
  char *buffer;
  size_t allocated_size;
  size_t recv_size;
  size_t recv_processed;
};
struct proxy_info {
  struct hostname host;
  long port;
  curl_proxytype proxytype;
  char *user;
  char *passwd;
};
struct http_connect_state {
  struct dynbuf rcvbuf;
  enum keeponval {
    KEEPON_DONE,
    KEEPON_CONNECT,
    KEEPON_IGNORE
  } keepon;
  curl_off_t cl;
  enum {
    TUNNEL_INIT,
    TUNNEL_CONNECT,
    TUNNEL_COMPLETE
  } tunnel_state;
  _Bool chunked_encoding;
  _Bool close_connection;
};
struct ldapconninfo;
enum connect_t {
  CONNECT_INIT,
  CONNECT_SOCKS_INIT,
  CONNECT_SOCKS_SEND,
  CONNECT_SOCKS_READ_INIT,
  CONNECT_SOCKS_READ,
  CONNECT_GSSAPI_INIT,
  CONNECT_AUTH_INIT,
  CONNECT_AUTH_SEND,
  CONNECT_AUTH_READ,
  CONNECT_REQ_INIT,
  CONNECT_RESOLVING,
  CONNECT_RESOLVED,
  CONNECT_RESOLVE_REMOTE,
  CONNECT_REQ_SEND,
  CONNECT_REQ_SENDING,
  CONNECT_REQ_READ,
  CONNECT_REQ_READ_MORE,
  CONNECT_DONE
};
struct connstate {
  enum connect_t state;
  __int64 outstanding;
  unsigned char *outp;
};
struct connectdata {
  struct Curl_easy *data;
  struct connstate cnnct;
  struct Curl_llist_element bundle_node;
  struct Curl_chunker chunk;
  curl_closesocket_callback fclosesocket;
  void *closesocket_client;
  long connection_id;
  struct Curl_dns_entry *dns_entry;
  struct Curl_addrinfo *ip_addr;
  struct Curl_addrinfo *tempaddr[2];
  unsigned int scope_id;
  enum {
    TRNSPRT_TCP = 3,
    TRNSPRT_UDP = 4,
    TRNSPRT_QUIC = 5
  } transport;
  struct hostname host;
  char *hostname_resolve;
  char *secondaryhostname;
  struct hostname conn_to_host;
  struct proxy_info socks_proxy;
  struct proxy_info http_proxy;
  int port;
  int remote_port;
  int conn_to_port;
  unsigned short secondary_port;
  char primary_ip[sizeof("ffff:ffff:ffff:ffff:ffff:ffff:255.255.255.255")];
  unsigned char ip_version;
  char *user;
  char *passwd;
  char *options;
  char *sasl_authzid;
  int httpversion;
  int rtspversion;
  struct curltime now;
  struct curltime created;
  struct curltime lastused;
  curl_socket_t sock[2];
  curl_socket_t tempsock[2];
  int tempfamily[2];
  Curl_recv *recv[2];
  Curl_send *send[2];
  struct postponed_data postponed[2];
  struct ssl_connect_data ssl[2];
  struct ssl_connect_data proxy_ssl[2];
  void *ssl_extra;
  struct ssl_primary_config ssl_config;
  struct ssl_primary_config proxy_ssl_config;
  struct ConnectBits bits;
  int num_addr;
  struct curltime connecttime;
  timediff_t timeoutms_per_addr[2];
  const struct Curl_handler *handler;
  const struct Curl_handler *given;
  struct curltime keepalive;
  curl_socket_t sockfd;
  curl_socket_t writesockfd;
  struct kerberos5data krb5;
  struct Curl_llist easyq;
  curl_seek_callback seek_func;
  void *seek_client;
  CtxtHandle *sslContext;
  curlntlm http_ntlm_state;
  curlntlm proxy_ntlm_state;
  struct ntlmdata ntlm;
  struct ntlmdata proxyntlm;
  curlnegotiate http_negotiate_state;
  curlnegotiate proxy_negotiate_state;
  struct negotiatedata negotiate;
  struct negotiatedata proxyneg;
  struct dynbuf trailer;
  union {
    struct ftp_conn ftpc;
    struct http_conn httpc;
    struct ssh_conn sshc;
    struct tftp_state_data *tftpc;
    struct imap_conn imapc;
    struct pop3_conn pop3c;
    struct smtp_conn smtpc;
    struct rtsp_conn rtspc;
    struct smb_conn smbc;
    void *rtmp;
    struct ldapconninfo *ldapc;
    struct mqtt_conn mqtt;
  } proto;
  struct http_connect_state *connect_state;
  struct connectbundle *bundle;
  char *unix_domain_socket;
  char *localdev;
  int localportrange;
  int cselect_bits;
  int waitfor;
  int negnpn;
  int socks5_gssapi_enctype;
  unsigned short localport;
};
struct PureInfo {
  int httpcode;
  int httpproxycode;
  int httpversion;
  time_t filetime;
  curl_off_t header_size;
  curl_off_t request_size;
  unsigned long proxyauthavail;
  unsigned long httpauthavail;
  long numconnects;
  char *contenttype;
  char *wouldredirect;
  curl_off_t retry_after;
  char conn_primary_ip[sizeof("ffff:ffff:ffff:ffff:ffff:ffff:255.255.255.255")];
  long conn_primary_port;
  char conn_local_ip[sizeof("ffff:ffff:ffff:ffff:ffff:ffff:255.255.255.255")];
  long conn_local_port;
  const char *conn_scheme;
  unsigned int conn_protocol;
  struct curl_certinfo certs;
  CURLproxycode pxcode;
  _Bool timecond;
};
struct Progress {
  time_t lastshow;
  curl_off_t size_dl;
  curl_off_t size_ul;
  curl_off_t downloaded;
  curl_off_t uploaded;
  curl_off_t current_speed;
  int width;
  int flags;
  timediff_t timespent;
  curl_off_t dlspeed;
  curl_off_t ulspeed;
  timediff_t t_nslookup;
  timediff_t t_connect;
  timediff_t t_appconnect;
  timediff_t t_pretransfer;
  timediff_t t_starttransfer;
  timediff_t t_redirect;
  struct curltime start;
  struct curltime t_startsingle;
  struct curltime t_startop;
  struct curltime t_acceptdata;
  struct curltime ul_limit_start;
  curl_off_t ul_limit_size;
  struct curltime dl_limit_start;
  curl_off_t dl_limit_size;
  curl_off_t speeder[ (5 + 1) ];
  struct curltime speeder_time[ (5 + 1) ];
  int speeder_c;
  _Bool callback;
  _Bool is_t_startransfer_set;
};
typedef enum {
    RTSPREQ_NONE,
    RTSPREQ_OPTIONS,
    RTSPREQ_DESCRIBE,
    RTSPREQ_ANNOUNCE,
    RTSPREQ_SETUP,
    RTSPREQ_PLAY,
    RTSPREQ_PAUSE,
    RTSPREQ_TEARDOWN,
    RTSPREQ_GET_PARAMETER,
    RTSPREQ_SET_PARAMETER,
    RTSPREQ_RECORD,
    RTSPREQ_RECEIVE,
    RTSPREQ_LAST
} Curl_RtspReq;
struct auth {
  unsigned long want;
  unsigned long picked;
  unsigned long avail;
  _Bool done;
  _Bool multipass;
  _Bool iestyle;
};
struct Curl_http2_dep {
  struct Curl_http2_dep *next;
  struct Curl_easy *data;
};
struct tempbuf {
  struct dynbuf b;
  int type;
};
typedef enum {
  EXPIRE_100_TIMEOUT,
  EXPIRE_ASYNC_NAME,
  EXPIRE_CONNECTTIMEOUT,
  EXPIRE_DNS_PER_NAME,
  EXPIRE_DNS_PER_NAME2,
  EXPIRE_HAPPY_EYEBALLS_DNS,
  EXPIRE_HAPPY_EYEBALLS,
  EXPIRE_MULTI_PENDING,
  EXPIRE_RUN_NOW,
  EXPIRE_SPEEDCHECK,
  EXPIRE_TIMEOUT,
  EXPIRE_TOOFAST,
  EXPIRE_QUIC,
  EXPIRE_LAST
} expire_id;
typedef enum {
  TRAILERS_NONE,
  TRAILERS_INITIALIZED,
  TRAILERS_SENDING,
  TRAILERS_DONE
} trailers_state;
struct time_node {
  struct Curl_llist_element list;
  struct curltime time;
  expire_id eid;
};
struct urlpieces {
  char *scheme;
  char *hostname;
  char *port;
  char *user;
  char *password;
  char *options;
  char *path;
  char *query;
};
struct UrlState {
  struct conncache *conn_cache;
  int retrycount;
  struct curltime keeps_speed;
  long lastconnect_id;
  struct dynbuf headerb;
  char *buffer;
  char *ulbuf;
  curl_off_t current_speed;
  char *first_host;
  int first_remote_port;
  struct Curl_ssl_session *session;
  long sessionage;
  struct tempbuf tempwrite[3];
  unsigned int tempcount;
  int os_errno;
  char *scratch;
  struct digestdata digest;
  struct digestdata proxydigest;
  struct auth authhost;
  struct auth authproxy;
  struct Curl_async async;
  struct curltime expiretime;
  struct Curl_tree timenode;
  struct Curl_llist timeoutlist;
  struct time_node expires[EXPIRE_LAST];
  char *most_recent_ftp_entrypath;
  int httpversion;
  char *range;
  curl_off_t resume_from;
  long rtsp_next_client_CSeq;
  long rtsp_next_server_CSeq;
  long rtsp_CSeq_recv;
  curl_off_t infilesize;
  size_t drain;
  curl_read_callback fread_func;
  void *in;
  struct Curl_easy *stream_depends_on;
  int stream_weight;
  CURLU *uh;
  struct urlpieces up;
  Curl_HttpReq httpreq;
  size_t trailers_bytes_sent;
  struct dynbuf trailers_buf;
  trailers_state trailers_state;
  struct dynamically_allocated_data {
    char *proxyuserpwd;
    char *uagent;
    char *accept_encoding;
    char *userpwd;
    char *rangeline;
    char *ref;
    char *host;
    char *cookiehost;
    char *rtsp_transport;
    char *te;
  } aptr;
  _Bool multi_owned_by_easy;
  _Bool this_is_a_follow;
  _Bool refused_stream;
  _Bool errorbuf;
  _Bool allow_port;
  _Bool authproblem;
  _Bool ftp_trying_alternative;
  _Bool wildcardmatch;
  _Bool expect100header;
  _Bool disableexpect;
  _Bool use_range;
  _Bool rangestringalloc;
  _Bool done;
  _Bool stream_depends_e;
  _Bool previouslypending;
  _Bool cookie_engine;
};
struct DynamicStatic {
  char *url;
  char *referer;
  struct curl_slist *cookielist;
  struct curl_slist *resolve;
  _Bool url_alloc;
  _Bool referer_alloc;
  _Bool wildcard_resolve;
};
enum dupstring {
  STRING_CERT_ORIG,
  STRING_CERT_PROXY,
  STRING_CERT_TYPE_ORIG,
  STRING_CERT_TYPE_PROXY,
  STRING_COOKIE,
  STRING_COOKIEJAR,
  STRING_CUSTOMREQUEST,
  STRING_DEFAULT_PROTOCOL,
  STRING_DEVICE,
  STRING_ENCODING,
  STRING_FTP_ACCOUNT,
  STRING_FTP_ALTERNATIVE_TO_USER,
  STRING_FTPPORT,
  STRING_KEY_ORIG,
  STRING_KEY_PROXY,
  STRING_KEY_PASSWD_ORIG,
  STRING_KEY_PASSWD_PROXY,
  STRING_KEY_TYPE_ORIG,
  STRING_KEY_TYPE_PROXY,
  STRING_KRB_LEVEL,
  STRING_NETRC_FILE,
  STRING_PROXY,
  STRING_PRE_PROXY,
  STRING_SET_RANGE,
  STRING_SET_REFERER,
  STRING_SET_URL,
  STRING_SSL_CAPATH_ORIG,
  STRING_SSL_CAPATH_PROXY,
  STRING_SSL_CAFILE_ORIG,
  STRING_SSL_CAFILE_PROXY,
  STRING_SSL_PINNEDPUBLICKEY_ORIG,
  STRING_SSL_PINNEDPUBLICKEY_PROXY,
  STRING_SSL_CIPHER_LIST_ORIG,
  STRING_SSL_CIPHER_LIST_PROXY,
  STRING_SSL_CIPHER13_LIST_ORIG,
  STRING_SSL_CIPHER13_LIST_PROXY,
  STRING_SSL_EGDSOCKET,
  STRING_SSL_RANDOM_FILE,
  STRING_USERAGENT,
  STRING_SSL_CRLFILE_ORIG,
  STRING_SSL_CRLFILE_PROXY,
  STRING_SSL_ISSUERCERT_ORIG,
  STRING_SSL_ISSUERCERT_PROXY,
  STRING_SSL_ENGINE,
  STRING_USERNAME,
  STRING_PASSWORD,
  STRING_OPTIONS,
  STRING_PROXYUSERNAME,
  STRING_PROXYPASSWORD,
  STRING_NOPROXY,
  STRING_RTSP_SESSION_ID,
  STRING_RTSP_STREAM_URI,
  STRING_RTSP_TRANSPORT,
  STRING_SSH_PRIVATE_KEY,
  STRING_SSH_PUBLIC_KEY,
  STRING_SSH_HOST_PUBLIC_KEY_MD5,
  STRING_SSH_KNOWNHOSTS,
  STRING_PROXY_SERVICE_NAME,
  STRING_SERVICE_NAME,
  STRING_MAIL_FROM,
  STRING_MAIL_AUTH,
  STRING_TLSAUTH_USERNAME_ORIG,
  STRING_TLSAUTH_USERNAME_PROXY,
  STRING_TLSAUTH_PASSWORD_ORIG,
  STRING_TLSAUTH_PASSWORD_PROXY,
  STRING_BEARER,
  STRING_UNIX_SOCKET_PATH,
  STRING_TARGET,
  STRING_DOH,
  STRING_ALTSVC,
  STRING_HSTS,
  STRING_SASL_AUTHZID,
  STRING_DNS_SERVERS,
  STRING_DNS_INTERFACE,
  STRING_DNS_LOCAL_IP4,
  STRING_DNS_LOCAL_IP6,
  STRING_SSL_EC_CURVES,
  STRING_LASTZEROTERMINATED,
  STRING_COPYPOSTFIELDS,
  STRING_AWS_SIGV4,
  STRING_LAST
};
enum dupblob {
  BLOB_CERT_ORIG,
  BLOB_CERT_PROXY,
  BLOB_KEY_ORIG,
  BLOB_KEY_PROXY,
  BLOB_SSL_ISSUERCERT_ORIG,
  BLOB_SSL_ISSUERCERT_PROXY,
  BLOB_LAST
};
typedef int (*multidone_func)(struct Curl_easy *easy, CURLcode result);
struct UserDefined {
  FILE *err;
  void *debugdata;
  char *errorbuffer;
  long proxyport;
  void *out;
  void *in_set;
  void *writeheader;
  void *rtp_out;
  long use_port;
  unsigned long httpauth;
  unsigned long proxyauth;
  unsigned long socks5auth;
  long followlocation;
  long maxredirs;
  int keep_post;
  void *postfields;
  curl_seek_callback seek_func;
  curl_off_t postfieldsize;
  unsigned short localport;
  int localportrange;
  curl_write_callback fwrite_func;
  curl_write_callback fwrite_header;
  curl_write_callback fwrite_rtp;
  curl_read_callback fread_func_set;
  curl_progress_callback fprogress;
  curl_xferinfo_callback fxferinfo;
  curl_debug_callback fdebug;
  curl_ioctl_callback ioctl_func;
  curl_sockopt_callback fsockopt;
  void *sockopt_client;
  curl_opensocket_callback fopensocket;
  void *opensocket_client;
  curl_closesocket_callback fclosesocket;
  void *closesocket_client;
  void *seek_client;
  curl_conv_callback convfromnetwork;
  curl_conv_callback convtonetwork;
  curl_conv_callback convfromutf8;
  void *progress_client;
  void *ioctl_client;
  long timeout;
  long connecttimeout;
  long accepttimeout;
  long happy_eyeballs_timeout;
  long server_response_timeout;
  long maxage_conn;
  long tftp_blksize;
  curl_off_t filesize;
  long low_speed_limit;
  long low_speed_time;
  curl_off_t max_send_speed;
  curl_off_t max_recv_speed;
  curl_off_t set_resume_from;
  struct curl_slist *headers;
  struct curl_slist *proxyheaders;
  struct curl_httppost *httppost;
  curl_mimepart mimepost;
  struct curl_slist *quote;
  struct curl_slist *postquote;
  struct curl_slist *prequote;
  struct curl_slist *source_quote;
  struct curl_slist *source_prequote;
  struct curl_slist *source_postquote;
  struct curl_slist *telnet_options;
  struct curl_slist *resolve;
  struct curl_slist *connect_to;
  curl_TimeCond timecondition;
  curl_proxytype proxytype;
  time_t timevalue;
  Curl_HttpReq method;
  long httpversion;
  struct ssl_config_data ssl;
  struct ssl_config_data proxy_ssl;
  struct ssl_general_config general_ssl;
  long dns_cache_timeout;
  long buffer_size;
  size_t upload_buffer_size;
  void *private_data;
  struct curl_slist *http200aliases;
  unsigned char ipver;
  curl_off_t max_filesize;
  int ftp_create_missing_dirs;
  curl_sshkeycallback ssh_keyfunc;
  void *ssh_keyfunc_userp;
  enum CURL_NETRC_OPTION
       use_netrc;
  curl_usessl use_ssl;
  long new_file_perms;
  long new_directory_perms;
  long ssh_auth_types;
  char *str[STRING_LAST];
  struct curl_blob *blobs[BLOB_LAST];
  unsigned int scope_id;
  long allowed_protocols;
  long redir_protocols;
  struct curl_slist *mail_rcpt;
  Curl_RtspReq rtspreq;
  long rtspversion;
  curl_chunk_bgn_callback chunk_bgn;
  curl_chunk_end_callback chunk_end;
  curl_fnmatch_callback fnmatch;
  void *fnmatch_data;
  long gssapi_delegation;
  long tcp_keepidle;
  long tcp_keepintvl;
  size_t maxconnects;
  long expect_100_timeout;
  struct Curl_easy *stream_depends_on;
  int stream_weight;
  struct Curl_http2_dep *stream_dependents;
  curl_resolver_start_callback resolver_start;
  void *resolver_start_client;
  long upkeep_interval_ms;
  multidone_func fmultidone;
  struct Curl_easy *dohfor;
  CURLU *uh;
  void *trailer_data;
  curl_trailer_callback trailer_callback;
  _Bool is_fread_set;
  _Bool is_fwrite_set;
  _Bool free_referer;
  _Bool tftp_no_options;
  _Bool sep_headers;
  _Bool cookiesession;
  _Bool crlf;
  _Bool strip_path_slash;
  _Bool ssh_compression;
  _Bool get_filetime;
  _Bool tunnel_thru_httpproxy;
  _Bool prefer_ascii;
  _Bool ftp_append;
  _Bool ftp_list_only;
  _Bool hide_progress;
  _Bool http_fail_on_error;
  _Bool http_keep_sending_on_error;
  _Bool http_follow_location;
  _Bool http_transfer_encoding;
  _Bool allow_auth_to_other_hosts;
  _Bool include_header;
  _Bool http_set_referer;
  _Bool http_auto_referer;
  _Bool opt_no_body;
  _Bool upload;
  _Bool verbose;
  _Bool krb;
  _Bool reuse_forbid;
  _Bool reuse_fresh;
  _Bool no_signal;
  _Bool tcp_nodelay;
  _Bool ignorecl;
  _Bool connect_only;
  _Bool http_te_skip;
  _Bool http_ce_skip;
  _Bool proxy_transfer_mode;
  _Bool socks5_gssapi_nec;
  _Bool sasl_ir;
  _Bool wildcard_enabled;
  _Bool tcp_keepalive;
  _Bool tcp_fastopen;
  _Bool ssl_enable_npn;
  _Bool ssl_enable_alpn;
  _Bool path_as_is;
  _Bool pipewait;
  _Bool suppress_connect_headers;
  _Bool dns_shuffle_addresses;
  _Bool stream_depends_e;
  _Bool haproxyprotocol;
  _Bool abstract_unix_socket;
  _Bool disallow_username_in_url;
  _Bool doh;
  _Bool doh_get;
  _Bool http09_allowed;
  _Bool mail_rcpt_allowfails;
};
struct Names {
  struct Curl_hash *hostcache;
  enum {
    HCACHE_NONE,
    HCACHE_MULTI,
    HCACHE_SHARED
  } hostcachetype;
};
struct Curl_easy {
  unsigned int magic;
  struct Curl_easy *next;
  struct Curl_easy *prev;
  struct connectdata *conn;
  struct Curl_llist_element connect_queue;
  struct Curl_llist_element conn_queue;
  CURLMstate mstate;
  CURLcode result;
  struct Curl_message msg;
  curl_socket_t sockets[5];
  int actions[5];
  int numsocks;
  struct Names dns;
  struct Curl_multi *multi;
  struct Curl_multi *multi_easy;
  struct Curl_share *share;
  struct SingleRequest req;
  struct UserDefined set;
  struct DynamicStatic change;
  struct CookieInfo *cookies;
  struct altsvcinfo *asi;
  struct Progress progress;
  struct UrlState state;
  struct PureInfo info;
  struct curl_tlssessioninfo tsi;
};
struct Curl_share {
  unsigned int magic;
  unsigned int specifier;
  unsigned int dirty;
  curl_lock_function lockfunc;
  curl_unlock_function unlockfunc;
  void *clientdata;
  struct conncache conn_cache;
  struct Curl_hash hostcache;
  struct CookieInfo *cookies;
  struct Curl_ssl_session *sslsession;
  size_t max_ssl_sessions;
  long sessionage;
};
extern curl_free_callback gpfn_00000001418A86E8;   // 0x00000001418A86E8
void mstate(struct Curl_easy *data, CURLMstate state );
CURLcode sub_0000000140AFCD40(struct Curl_easy *data, CURLcode status, _Bool premature);   // 0x0000000140AFCD40
// iblis: differs the debug build's source gives it this prototype
int domore_getsock(struct Curl_easy *data, struct connectdata *conn, curl_socket_t *socks);
int doing_getsock(struct Curl_easy *data, struct connectdata *conn, curl_socket_t *socks);
// 0x0000000140AFF6E0
CURLMcode sub_0000000140AFF6E0(struct Curl_multi *multi) {
  struct Curl_easy *data;
  struct Curl_easy *nextdata;
  if(((multi) && (multi)->magic == 0x000bab1e)) {
    if(multi->in_callback)
      return CURLM_RECURSIVE_API_CALL;
    multi->magic = 0;
    data = multi->easyp;
    while(data) {
      nextdata = data->next;
      if(!data->state.done && data->conn)
        (void)sub_0000000140AFCD40(data, CURLE_OK, 1);
      if(data->dns.hostcachetype == HCACHE_MULTI) {
        Curl_hostcache_clean(data, data->dns.hostcache);
        data->dns.hostcache = ((void *)0);
        data->dns.hostcachetype = HCACHE_NONE;
      }
      data->state.conn_cache = ((void *)0);
      data->multi = ((void *)0);
      data = nextdata;
    }
    sub_0000000140B15D60(&multi->conn_cache);
    sub_0000000140B19E60(&multi->sockhash);
    Curl_conncache_destroy_c2(&multi->conn_cache);
    Curl_llist_destroy_c1(&multi->msglist, ((void *)0));
    Curl_llist_destroy_c1(&multi->pending, ((void *)0));
    sub_0000000140B19E60(&multi->hostcache);
                                 ;
    closesocket((multi->wakeup_pair[0]));
    closesocket((multi->wakeup_pair[1]));
    gpfn_00000001418A86E8(multi);
    return CURLM_OK;
  }
  return CURLM_BAD_HANDLE;
}
