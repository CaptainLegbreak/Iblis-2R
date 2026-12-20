// curl's Curl_setblob (lib/setopt.c): frees the old blob, then stores a copy of the new one, with the data placed
// after the struct when the blob asks to be copied.
#include <string.h>

typedef void (*FreeFunc_140B7F730)(void* pMemory);
typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern FreeFunc_140B7F730 gpfn_0000000141997548;   // 0x0000000141997548
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558

#define CURL_BLOB_COPY 1
#define CURL_MAX_INPUT_LENGTH 8000000
#define CURLE_OK 0
#define CURLE_OUT_OF_MEMORY 27
#define CURLE_BAD_FUNCTION_ARGUMENT 43

struct curl_blob
{
    void* data;                             // 0x00
    unsigned long long len;                 // 0x08
    unsigned int flags;                     // 0x10
};

// 0x0000000140B7BBC0
int Curl_setblob(curl_blob** blobp, const curl_blob* blob)
{
    gpfn_0000000141997548(*blobp);
    *blobp = nullptr;
    if (blob)
    {
        curl_blob* nblob;
        if (blob->len > CURL_MAX_INPUT_LENGTH)
            return CURLE_BAD_FUNCTION_ARGUMENT;
        nblob = (curl_blob*)gpfn_0000000141998558(sizeof(curl_blob) + ((blob->flags & CURL_BLOB_COPY) ? blob->len : 0));
        if (!nblob)
            return CURLE_OUT_OF_MEMORY;
        *nblob = *blob;
        if (blob->flags & CURL_BLOB_COPY)
        {
            nblob->data = (char*)nblob + sizeof(curl_blob);
            memcpy(nblob->data, blob->data, blob->len);
        }
        *blobp = nblob;
        return CURLE_OK;
    }
    return CURLE_OK;
}
