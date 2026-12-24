#include <cstdint>
// Non-original partial byte buffer and explicit hidden file-handle result view.
struct Buffer
{
    char* pData;
    unsigned long long count, capacity;
};
extern unsigned char g_0000000141C78730;                        // 0x0000000141C78730
extern unsigned char g_0000000141C781E7;                        // 0x0000000141C781E7
int sub_000000014005F740(char*, const char*, ...);              // 0x000000014005F740
void sub_00000001401F84B0(unsigned char, const char*, Buffer*); // 0x00000001401F84B0
void sub_00000001401FBF40(void**, unsigned char, const char*);  // 0x00000001401FBF40
struct ByteVector_1400E84F0;
unsigned char* sub_0000000140208540(ByteVector_1400E84F0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x0000000140208540
extern "C" __declspec(dllimport) int WriteFile(void*, const void*, unsigned, unsigned*, void*);
extern "C" __declspec(dllimport) unsigned GetLastError();
extern "C" __declspec(dllimport) int CloseHandle(void*);
// 0x00000001401FC080
void sub_00000001401FC080(unsigned char version, const char* name, Buffer* buffer)
{ // Non-original value context groups the retained byte version and buffer.
    struct WriteContext
    {
        Buffer* buffer;
        unsigned char version;
    };
    WriteContext context = {buffer, version};
    char path[780];
    sub_000000014005F740(path, "%s.bin", name);
    if (!g_0000000141C78730)
        sub_00000001401F84B0(context.version, path, context.buffer);
    else if (g_0000000141C781E7)
    {
        void* storage;
        sub_00000001401FBF40(&storage, context.version, path);
        struct { void* v; } handleHeld;   // non-original: a one-member struct decides the register
    handleHeld.v = storage;
        if (handleHeld.v != (void*)-1)
        {
            if (!context.buffer->count)
            {
                char zero = 0, status;
                sub_0000000140208540((ByteVector_1400E84F0*)context.buffer, (unsigned char*)context.buffer->pData, (const unsigned char*)((const char*)&zero), (const unsigned char*)((const char*)&status));
            }
            if (!WriteFile(handleHeld.v, context.buffer->pData, (unsigned)context.buffer->count, (unsigned*)&storage, nullptr))
                GetLastError();
            CloseHandle(handleHeld.v);
        }
    }
}
