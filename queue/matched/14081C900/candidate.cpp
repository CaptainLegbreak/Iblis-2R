// Formats a network address and port as text ("a.b.c.d:port", "[v6]:port" or "0.0.0.0:port").
extern "C" __declspec(dllimport) unsigned long __stdcall ntohl(unsigned long);

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Value_14081C560 { union { void* pointer; unsigned scalar; unsigned long long words[2]; } payload; union { unsigned long long tag; struct { unsigned kind, padding; }; }; };
Value_14081C560* sub_000000014081C560(Value_14081C560* p, const Value_14081C560* q);   // 0x000000014081C560
void sub_000000014081C620(Value_14081C560* p);                                         // 0x000000014081C620
void sub_000000014081C0D0(const unsigned char* src, char* dst);                        // 0x000000014081C0D0
int sub_000000014081CA30(char* szBuffer, const char* szFormat, ...);                   // 0x000000014081CA30

inline void Destroy_14081C900(Value_14081C560* p)
{
    if ((int)p->tag == 3)
    {
        void* pText = p->payload.pointer;
        if (pText)
            sub_0000000140BB4BD0()->Free(pText);
    }
}

// 0x000000014081C900
char* sub_000000014081C900(char* szOut, const Value_14081C560* pAddress, unsigned short nPort)
{
    Value_14081C560 tAddress = {};
    sub_000000014081C560(&tAddress, pAddress);
    sub_000000014081C620(&tAddress);
    switch ((int)tAddress.tag)
    {
    case 0:
        sub_000000014081CA30(szOut, "0.0.0.0:%d", nPort);
        break;
    case 1:
    {
        unsigned int nIp = ntohl(tAddress.payload.scalar);
        sub_000000014081CA30(szOut, "%d.%d.%d.%d:%d", nIp >> 24, (nIp >> 16) & 0xFF, (nIp >> 8) & 0xFF, nIp & 0xFF, nPort);
        break;
    }
    case 2:
    {
        char szText[64];
        sub_000000014081C0D0((const unsigned char*)&tAddress.payload, szText);
        sub_000000014081CA30(szOut, "[%s]:%d", szText, nPort);
        break;
    }
    default:
        Destroy_14081C900(&tAddress);
        break;
    }
    return szOut;
}
