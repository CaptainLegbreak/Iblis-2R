#include <string.h>
struct z_stream_140B52050
{
    unsigned char* next_in;     // 0x00
    unsigned int avail_in;      // 0x08
    unsigned long total_in;     // 0x0C
    unsigned char* next_out;    // 0x10
    unsigned int avail_out;     // 0x18
    unsigned long total_out;    // 0x1C
    char* msg;                  // 0x20
    void* state;                // 0x28
    void* (*zalloc)(void* opaque, unsigned int items, unsigned int size);   // 0x30
    void (*zfree)(void* opaque, void* address);                             // 0x38
    void* opaque;               // 0x40
    int data_type;              // 0x48
    unsigned long adler;        // 0x4C
    unsigned long reserved;     // 0x50
};

void* sub_0000000140B51FC0(void* pUnused, unsigned int nCount, unsigned int nSize);   // 0x0000000140B51FC0
void sub_0000000140B52010(void* pUnused, void* pMemory);   // 0x0000000140B52010
int sub_0000000140BD9C20(z_stream_140B52050* pStream, int nLevel, unsigned int nWindowBits, unsigned int nWindowBits2);   // 0x0000000140BD9C20
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// Starts a deflate stream with the engine's allocator, logging the zlib error on failure: 0 when it worked, 3 for a
// stream error (bad parameters), 1 otherwise.
// 0x0000000140B52050
int sub_0000000140B52050(z_stream_140B52050* pStream, int nLevel, unsigned int nWindowBits)
{
    memset(pStream, 0, sizeof(*pStream));
    pStream->zalloc = sub_0000000140B51FC0;
    pStream->zfree = sub_0000000140B52010;
    int nError = sub_0000000140BD9C20(pStream, nLevel, nWindowBits, nWindowBits);
    if (!nError)
        return 0;
    sub_0000000140BD1C10("tact", 4, "<>", 0, "Zlib deflateInit2 failed using compression level %d and window bits %u. Error (%d): %s", nLevel, nWindowBits, nError, pStream->msg ? pStream->msg : "error");
    return nError == -2 ? 3 : 1;
}
