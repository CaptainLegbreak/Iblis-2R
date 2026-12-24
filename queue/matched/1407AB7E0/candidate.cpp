// Formats a network address and port as text ("a.b.c.d:port", "[v6]:port" or "0.0.0.0:port").
extern "C" __declspec(dllimport) unsigned long __stdcall ntohl(unsigned long);

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Value_1407AB440 { union { void* pointer; unsigned scalar; unsigned long long words[2]; } payload; union { unsigned long long tag; struct { unsigned kind, padding; }; }; };
Value_1407AB440* sub_00000001407AB440(Value_1407AB440* p, const Value_1407AB440* q);   // 0x00000001407AB440
void Normalize(Value_1407AB440* p);                                         // 0x00000001407AB500
void sub_00000001407AAFB0(const unsigned char* src, char* dst);                        // 0x00000001407AAFB0
int sub_00000001407AB910(char* szBuffer, const char* szFormat, ...);                   // 0x00000001407AB910

inline void Destroy_1407AB7E0(Value_1407AB440* p)
{
    if ((int)p->tag == 3)
    {
        void* pText = p->payload.pointer;
        if (pText)
            sub_0000000140B3AC60()->Free(pText);
    }
}

// 0x00000001407AB7E0
char* sub_00000001407AB7E0(char* szOut, const Value_1407AB440* pAddress, unsigned short nPort)
{
    Value_1407AB440 tAddress = {};
    sub_00000001407AB440(&tAddress, pAddress);
    Normalize(&tAddress);
    switch ((int)tAddress.tag)
    {
    case 0:
        sub_00000001407AB910(szOut, "0.0.0.0:%d", nPort);
        break;
    case 1:
    {
        unsigned int nIp = ntohl(tAddress.payload.scalar);
        sub_00000001407AB910(szOut, "%d.%d.%d.%d:%d", nIp >> 24, (nIp >> 16) & 0xFF, (nIp >> 8) & 0xFF, nIp & 0xFF, nPort);
        break;
    }
    case 2:
    {
        char szText[64];
        sub_00000001407AAFB0((const unsigned char*)&tAddress.payload, szText);
        sub_00000001407AB910(szOut, "[%s]:%d", szText, nPort);
        break;
    }
    default:
        Destroy_1407AB7E0(&tAddress);
        break;
    }
    return szOut;
}
