// libcurl's Curl_mime_set_subparts (lib/mime.c, 7.7x): attaches a MIME structure as the multipart content of a part.
struct Curl_easy;
struct curl_mime_140B7FBF0;
struct Owner_140B7F430;
struct Owner_140B7F5D0;
struct Object_140B7F4D0;

void Curl_failf(Curl_easy* data, const char* fmt, ...);   // 0x0000000140B80AC0
void sub_0000000140B7F4D0(Object_140B7F4D0* pThis);   // 0x0000000140B7F4D0
int sub_0000000140B7F430(Owner_140B7F430* pOwner, void* pArg, int nFlags);   // 0x0000000140B7F430
void sub_0000000140B7F540(void* ptr);   // 0x0000000140B7F540
void sub_0000000140B7F5D0(Owner_140B7F5D0* pOwner);   // 0x0000000140B7F5D0

enum CURLcode
{
    CURLE_OK = 0,
    CURLE_BAD_FUNCTION_ARGUMENT = 43
};

enum mimekind
{
    MIMEKIND_NONE,
    MIMEKIND_DATA,
    MIMEKIND_FILE,
    MIMEKIND_CALLBACK,
    MIMEKIND_MULTIPART
};

typedef int (*curl_seek_callback)(void* arg, long long offset, int origin);
typedef void (*curl_free_callback)(void* ptr);

struct curl_mimepart_140B7FBF0
{
    Curl_easy* easy;                                // 0x00
    curl_mime_140B7FBF0* parent;                    // 0x08
    curl_mimepart_140B7FBF0* nextpart;              // 0x10
    mimekind kind;                                  // 0x18
    unsigned int flags;                             // 0x1C
    char* data;                                     // 0x20
    void* readfunc;                                 // 0x28
    curl_seek_callback seekfunc;                    // 0x30
    curl_free_callback freefunc;                    // 0x38
    void* arg;                                      // 0x40
    char aUnknown48[0x78 - 0x48];                   // 0x48
    long long datasize;                             // 0x78
};

struct curl_mime_140B7FBF0
{
    Curl_easy* easy;                                // 0x00
    curl_mimepart_140B7FBF0* parent;                // 0x08
};

// 0x0000000140B7FBF0
CURLcode sub_0000000140B7FBF0(curl_mimepart_140B7FBF0* part, curl_mime_140B7FBF0* subparts, int take_ownership)
{
    curl_mime_140B7FBF0* root;

    if (!part)
        return CURLE_BAD_FUNCTION_ARGUMENT;

    /* Accept setting twice the same subparts. */
    if (part->kind == MIMEKIND_MULTIPART && part->arg == subparts)
        return CURLE_OK;

    sub_0000000140B7F4D0((Object_140B7F4D0*)part);

    if (subparts)
    {
        /* Must belong to the same data handle. */
        if (part->easy && subparts->easy && part->easy != subparts->easy)
            return CURLE_BAD_FUNCTION_ARGUMENT;

        /* Should not have been attached already. */
        if (subparts->parent)
            return CURLE_BAD_FUNCTION_ARGUMENT;

        /* Should not be the part's root. */
        root = part->parent;
        if (root)
        {
            while (root->parent && root->parent->parent)
                root = root->parent->parent;
            if (subparts == root)
            {
                if (part->easy)
                    Curl_failf(part->easy, "Can't add itself as a subpart!");
                return CURLE_BAD_FUNCTION_ARGUMENT;
            }
        }

        subparts->parent = part;
        /* Subparts are processed internally: no read callback. */
        part->seekfunc = (curl_seek_callback)sub_0000000140B7F430;
        part->freefunc = take_ownership ? (curl_free_callback)sub_0000000140B7F540 : (curl_free_callback)sub_0000000140B7F5D0;
        part->arg = subparts;
        part->datasize = -1;
        part->kind = MIMEKIND_MULTIPART;
    }

    return CURLE_OK;
}
