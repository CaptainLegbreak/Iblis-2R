#include <cstdint>
// Non-original partial byte buffer and explicit hidden file-handle result view.
struct Buffer
{
    char* pData;
    unsigned long long count, capacity;
};
extern unsigned char g_0000000141D67941;                        // 0x0000000141D67941
extern unsigned char g_0000000141D673F7;                        // 0x0000000141D673F7
int sub_0000000140064500(char*, const char*, ...);              // 0x0000000140064500
void sub_000000014023D5F0(unsigned char, const char*, Buffer*); // 0x000000014023D5F0
void sub_0000000140241290(void**, unsigned char, const char*);  // 0x0000000140241290
struct ByteVector_140104BA0;
unsigned char* sub_000000014024D890(ByteVector_140104BA0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x000000014024D890
extern "C" __declspec(dllimport) int WriteFile(void*, const void*, unsigned, unsigned*, void*);
extern "C" __declspec(dllimport) unsigned GetLastError();
extern "C" __declspec(dllimport) int CloseHandle(void*);
// 0x00000001402413D0
void sub_00000001402413D0(unsigned char version, const char* name, Buffer* buffer)
{ // Non-original value context groups the retained byte version and buffer.
    struct WriteContext
    {
        Buffer* buffer;
        unsigned char version;
    };
    WriteContext context = {buffer, version};
    char path[780];
    sub_0000000140064500(path, "%s.bin", name);
    if (!g_0000000141D67941)
        sub_000000014023D5F0(context.version, path, context.buffer);
    else if (g_0000000141D673F7)
    {
        void* storage;
        sub_0000000140241290(&storage, context.version, path);
        struct { void* v; } handleHeld;   // non-original: a one-member struct decides the register
    handleHeld.v = storage;
        if (handleHeld.v != (void*)-1)
        {
            if (!context.buffer->count)
            {
                char zero = 0, status;
                sub_000000014024D890((ByteVector_140104BA0*)context.buffer, (unsigned char*)context.buffer->pData, (const unsigned char*)((const char*)&zero), (const unsigned char*)((const char*)&status));
            }
            if (!WriteFile(handleHeld.v, context.buffer->pData, (unsigned)context.buffer->count, (unsigned*)&storage, nullptr))
                GetLastError();
            CloseHandle(handleHeld.v);
        }
    }
}
