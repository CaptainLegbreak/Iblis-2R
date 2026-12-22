// curl's smb_connect (lib/smb.c): needs a user name and password, allocates the receive buffer, keeps the connection
// and splits the user name into domain and user at the first '/' or '\', else takes the host name as the domain.
typedef void* (*CurlMallocFunc)(unsigned long long nSize);
typedef char* (*StrdupFunc_140BA40F0)(const char* pText);
extern CurlMallocFunc gpfn_0000000141998558;         // 0x0000000141998558
extern StrdupFunc_140BA40F0 gpfn_0000000141997938;   // 0x0000000141997938

char* sub_000000014156F468(char* pString, int nCharacter);   // 0x000000014156F468

#define CURLE_OK 0
#define CURLE_OUT_OF_MEMORY 27
#define CURLE_LOGIN_DENIED 67
#define MAX_MESSAGE_SIZE 0x9000

enum smb_conn_state
{
    SMB_NOT_CONNECTED = 0,
    SMB_CONNECTING
};

struct smb_conn
{
    enum smb_conn_state state;              // 0x6D0
    char* user;                             // 0x6D8
    char* domain;                           // 0x6E0
    char unk0x6E8[0x700 - 0x6E8];
    char* recv_buf;                         // 0x700
};

struct connectdata
{
    char unk0x000[0xA8];
    struct { char* name; } host;            // 0x0A8
    char unk0x0B0[0x198 - 0xB0];
    char* user;                             // 0x198
    char unk0x1A0[0x3A9 - 0x1A0];
    struct
    {
        bool close;                         // 0x3A9
        char unk0x3AA[0x3AF - 0x3AA];
        bool user_passwd;                   // 0x3AF
    } bits;
    char unk0x3B0[0x6D0 - 0x3B0];
    struct smb_conn smbc;                   // 0x6D0
};

struct Curl_easy
{
    char unk0x00[0x18];
    struct connectdata* conn;               // 0x18
};

static __forceinline void connkeep(struct connectdata* conn)
{
    if (conn->bits.close)
        conn->bits.close = false;
}

// 0x0000000140BA40F0
int smb_connect(struct Curl_easy* data, bool* done)
{
    struct connectdata* conn = data->conn;
    struct smb_conn* smbc = &conn->smbc;
    char* slash;
    (void)done;

    if (!conn->bits.user_passwd)
        return CURLE_LOGIN_DENIED;

    smbc->state = SMB_CONNECTING;
    smbc->recv_buf = (char*)gpfn_0000000141998558(MAX_MESSAGE_SIZE);
    if (!smbc->recv_buf)
        return CURLE_OUT_OF_MEMORY;

    connkeep(conn);

    slash = sub_000000014156F468(conn->user, '/');
    if (!slash)
        slash = sub_000000014156F468(conn->user, '\\');

    if (slash)
    {
        smbc->user = slash + 1;
        smbc->domain = gpfn_0000000141997938(conn->user);
        if (!smbc->domain)
            return CURLE_OUT_OF_MEMORY;
        smbc->domain[slash - conn->user] = 0;
    }
    else
    {
        smbc->user = conn->user;
        smbc->domain = gpfn_0000000141997938(conn->host.name);
        if (!smbc->domain)
            return CURLE_OUT_OF_MEMORY;
    }

    return CURLE_OK;
}
