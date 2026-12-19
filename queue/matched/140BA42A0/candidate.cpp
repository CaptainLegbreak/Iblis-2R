// iblis: lang:c
// libcurl: sends the upload buffer once through the connection's send function and keeps what was not sent.
typedef unsigned long long size_t;
typedef long long ssize_t;
typedef int CURLcode;
#define CURLE_OK 0
#define CURLE_SEND_ERROR 55
#define CURLE_AGAIN 81

struct Curl_easy;
typedef ssize_t (*Curl_send)(struct Curl_easy* data, int sockindex, const void* buf, size_t len, CURLcode* err);

struct connectdata
{
    char pad000[0x1F8];
    unsigned long long sock1;               // 0x1F8
    char pad200[0x28];
    Curl_send send[2];                      // 0x228
    char pad238[0x4D0];
    void* pending;                          // 0x708
    size_t sendsize;                        // 0x710
    ssize_t sent;                           // 0x718
};

struct Curl_easy
{
    char pad000[0x18];
    struct connectdata* conn;               // 0x18
    char pad020[0xCF0];
    char* buf;                              // 0xD10
};

// 0x0000000140BA42A0
CURLcode sub_0000000140BA42A0(struct Curl_easy* data, size_t len, void* pending)
{
    struct connectdata* conn = data->conn;
    CURLcode result = CURLE_OK;
    int num = (conn->sock1 == 0);
    ssize_t bytes = conn->send[num](data, num, data->buf, len, &result);
    if (bytes < 0) {
        if (result) {
            if (result != CURLE_AGAIN)
                return result;
            bytes = 0;
        }
        else
            return CURLE_SEND_ERROR;
    }
    if ((size_t)bytes != len) {
        conn->sendsize = len;
        conn->sent = bytes;
    }
    conn->pending = pending;
    return CURLE_OK;
}
