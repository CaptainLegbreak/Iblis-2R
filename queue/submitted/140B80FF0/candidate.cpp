// iblis: lang:c
// libcurl's chop_write (lib/sendf.c), with Curl_set_in_callback (lib/multi.c) inlined.
#include <stddef.h>

#define CURL_MAX_WRITE_SIZE 16384
#define CURL_WRITEFUNC_PAUSE 0x10000001
#define CLIENTWRITE_BODY (1 << 0)
#define CLIENTWRITE_HEADER (1 << 1)
#define KEEP_RECV_PAUSE (1 << 4)
#define PROTOPT_NONETWORK (1 << 4)
#define CURLE_OK 0
#define CURLE_WRITE_ERROR 23

typedef size_t (*curl_write_callback)(char* buffer, size_t size, size_t nitems, void* outstream);

struct Curl_multi
{
    char aUnknown000[0x18A];
    unsigned char in_callback;          /* 0x18A */
};

struct Curl_handler
{
    char aUnknown00[0x84];
    unsigned int flags;                 /* 0x84 */
};

struct connectdata
{
    char aUnknown000[0x3E8];
    const struct Curl_handler* handler; /* 0x3E8 */
};

struct Curl_easy
{
    char aUnknown000[0x18];
    struct connectdata* conn;           /* 0x018 */
    char aUnknown020[0xD8 - 0x20];
    struct Curl_multi* multi;           /* 0x0D8 */
    struct Curl_multi* multi_easy;      /* 0x0E0 */
    char aUnknown0E8[0x164 - 0xE8];
    int keepon;                         /* 0x164 req.keepon */
    char aUnknown168[0x1F8 - 0x168];
    void* out;                          /* 0x1F8 set.out */
    char aUnknown200[0x208 - 0x200];
    void* writeheader;                  /* 0x208 set.writeheader */
    char aUnknown210[0x258 - 0x210];
    curl_write_callback fwrite_func;    /* 0x258 set.fwrite_func */
    curl_write_callback fwrite_header;  /* 0x260 set.fwrite_header */
};

void Curl_failf(struct Curl_easy* data, const char* fmt, ...);   // 0x0000000140B80AC0
struct Owner_140B80F30;
int sub_0000000140B80F30(struct Owner_140B80F30* pOwner, int nKey, const unsigned char* pMem, unsigned long long nLen);   // 0x0000000140B80F30

static void Curl_set_in_callback(struct Curl_easy* data, unsigned char value)
{
    /* might get called when there is no data pointer! */
    if (data)
    {
        if (data->multi_easy)
            data->multi_easy->in_callback = value;
        else if (data->multi)
            data->multi->in_callback = value;
    }
}

/* chop_write() writes chunks of data not larger than CURL_MAX_WRITE_SIZE via client write callback(s) and
 * takes care of pause requests from the callbacks.
 */
// 0x0000000140B80FF0
int chop_write(struct Curl_easy* data, int type, char* optr, size_t olen)
{
    struct connectdata* conn = data->conn;
    curl_write_callback writeheader = NULL;
    curl_write_callback writebody = NULL;
    char* ptr = optr;
    size_t len = olen;

    if (!len)
        return CURLE_OK;

    /* If reading is paused, append this data to the already held data for this type. */
    if (data->keepon & KEEP_RECV_PAUSE)
        return sub_0000000140B80F30((struct Owner_140B80F30*)data, type, (const unsigned char*)ptr, len);

    /* Determine the callback(s) to use. */
    if (type & CLIENTWRITE_BODY)
        writebody = data->fwrite_func;
    if ((type & CLIENTWRITE_HEADER) && (data->fwrite_header || data->writeheader)) {
        /* Write headers to the same callback or to the especially setup header callback function (added after
         * version 7.7.1). */
        writeheader = data->fwrite_header ? data->fwrite_header : data->fwrite_func;
    }

    /* Chop data, write chunks. */
    while (len) {
        size_t chunklen = len <= CURL_MAX_WRITE_SIZE ? len : CURL_MAX_WRITE_SIZE;

        if (writebody) {
            size_t wrote;
            Curl_set_in_callback(data, 1);
            wrote = writebody(ptr, 1, chunklen, data->out);
            Curl_set_in_callback(data, 0);

            if (CURL_WRITEFUNC_PAUSE == wrote) {
                if (conn->handler->flags & PROTOPT_NONETWORK) {
                    /* Protocols that work without network cannot be paused. This is actually only FILE:// just now,
                       and it can't pause since the transfer isn't done using the "normal" procedure. */
                    Curl_failf(data, "Write callback asked for PAUSE when not supported!");
                    return CURLE_WRITE_ERROR;
                }
                return sub_0000000140B80F30((struct Owner_140B80F30*)data, type, (const unsigned char*)ptr, len);
            }
            if (wrote != chunklen) {
                Curl_failf(data, "Failure writing output to destination");
                return CURLE_WRITE_ERROR;
            }
        }

        ptr += chunklen;
        len -= chunklen;
    }

    if (writeheader) {
        size_t wrote;

        ptr = optr;
        len = olen;

        Curl_set_in_callback(data, 1);
        wrote = writeheader(ptr, 1, len, data->writeheader);
        Curl_set_in_callback(data, 0);

        if (CURL_WRITEFUNC_PAUSE == wrote)
            /* here we pass in the HEADER bit only since if this was body as well then it was passed already and
               clearly that didn't trigger the pause, so this is saved for later with the HEADER bit only */
            return sub_0000000140B80F30((struct Owner_140B80F30*)data, CLIENTWRITE_HEADER, (const unsigned char*)ptr, len);
        if (wrote != len) {
            Curl_failf(data, "Failed writing header");
            return CURLE_WRITE_ERROR;
        }
    }

    return CURLE_OK;
}
