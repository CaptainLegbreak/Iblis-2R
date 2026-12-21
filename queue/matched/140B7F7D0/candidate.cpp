// 0x0000000140B7F7D0  curl_mime_addpart: allocates a new MIME part, initialises it and appends it to the mime.

#include <cstring>

typedef void* (*AllocFunc_140B7F7D0)(unsigned long long nSize);
extern AllocFunc_140B7F7D0 gpfn_0000000141998558;   // 0x0000000141998558

struct curl_mimepart_140B7F7D0;

struct curl_mime_140B7F7D0
{
    void* easy;                                     // 0x00
    curl_mimepart_140B7F7D0* parent;                // 0x08
    curl_mimepart_140B7F7D0* firstpart;             // 0x10
    curl_mimepart_140B7F7D0* lastpart;              // 0x18
};

struct mime_state_140B7F7D0
{
    int state;                                      // 0x00
    void* ptr;                                      // 0x08
    long long offset;                               // 0x10
};

struct curl_mimepart_140B7F7D0
{
    void* easy;                                     // 0x00
    curl_mime_140B7F7D0* parent;                    // 0x08
    curl_mimepart_140B7F7D0* nextpart;              // 0x10
    char aUnknown18[0x68];                          // 0x18
    mime_state_140B7F7D0 state;                     // 0x80
    char aUnknown98[0x120];                         // 0x98
    unsigned long long lastreadstatus;              // 0x1B8
};

static inline void mimesetstate_140B7F7D0(mime_state_140B7F7D0* state, int tok, void* ptr)
{
    state->state = tok;
    state->ptr = ptr;
    state->offset = 0;
}

static inline void Curl_mime_initpart_140B7F7D0(curl_mimepart_140B7F7D0* part, void* easy)
{
    memset((char*)part, 0, sizeof(*part));
    part->easy = easy;
    part->lastreadstatus = 1;
    mimesetstate_140B7F7D0(&part->state, 0, nullptr);
}

// 0x0000000140B7F7D0
curl_mimepart_140B7F7D0* sub_0000000140B7F7D0(curl_mime_140B7F7D0* mime)
{
    curl_mimepart_140B7F7D0* part;
    if (!mime)
        return nullptr;
    part = (curl_mimepart_140B7F7D0*)gpfn_0000000141998558(sizeof(*part));
    if (part)
    {
        Curl_mime_initpart_140B7F7D0(part, mime->easy);
        part->parent = mime;
        if (mime->lastpart)
            mime->lastpart->nextpart = part;
        else
            mime->firstpart = part;
        mime->lastpart = part;
    }
    return part;
}
