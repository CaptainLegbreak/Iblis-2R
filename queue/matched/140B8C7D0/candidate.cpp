// libcurl: resets a transfer handle's per-request state (counters, flags, two owned strings) and empties
// the hash at +0x1348; returns CURLE_OK.
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

#define Curl_safefree(ptr) do { gpfn_0000000141997548((ptr)); (ptr) = 0; } while (0)

#pragma pack(push, 4)
struct Owner_140B8BDA0
{
    char pad0000[0xB70];
    long long llB70;                            // 0xB70
    char padB78[0xB88 - 0xB78];
    long long llB88;                            // 0xB88
    long long llB90;                            // 0xB90
    long long llB98;                            // 0xB98
    long long llBA0;                            // 0xBA0
    long long llBA8;                            // 0xBA8
    long long llBB0;                            // 0xBB0
    char padBB8[0xCBD - 0xBB8];
    unsigned char bCBD;                         // 0xCBD
    char padCBE[0x1280 - 0xCBE];
    long long ll1280;                           // 0x1280
    int n1288;                                  // 0x1288
    char pad128C[0x4];
    long long ll1290;                           // 0x1290
    long long ll1298;                           // 0x1298
    long long ll12A0;                           // 0x12A0
    long long ll12A8;                           // 0x12A8
    int n12B0;                                  // 0x12B0
    char pad12B4[0x4];
    char* psz12B8;                              // 0x12B8
    char* psz12C0;                              // 0x12C0
    long long ll12C8;                           // 0x12C8
    unsigned char b12D0;                        // 0x12D0
    char pad12D1[0x1300 - 0x12D1];
    int n1300;                                  // 0x1300
    unsigned char b1304;                        // 0x1304
    char pad1305[0x1334 - 0x1305];
    int n1334;                                  // 0x1334
    long long ll1338;                           // 0x1338
    int n1340;                                  // 0x1340
    char pad1344[0x135C - 0x1344];
    unsigned char b135C;                        // 0x135C
};
#pragma pack(pop)

void sub_0000000140B8BDA0(Owner_140B8BDA0* self);   // 0x0000000140B8BDA0

// 0x0000000140B8C7D0
int sub_0000000140B8C7D0(Owner_140B8BDA0* data)
{
    data->ll1290 = -1;
    data->llB88 = 0;
    data->llB90 = 0;
    data->llB98 = 0;
    data->llBA0 = 0;
    data->llBA8 = 0;
    data->llB70 = 0;
    data->llBB0 = 0;
    data->bCBD = 0;
    data->ll1280 = 0;
    data->n1288 = 0;
    data->b135C = 0;
    data->ll1298 = 0;
    data->ll12A0 = 0;
    data->ll12A8 = 0;
    data->n12B0 = 0;
    Curl_safefree(data->psz12B8);
    Curl_safefree(data->psz12C0);
    data->b12D0 = 0;
    data->b1304 = 0;
    data->n1300 = 0;
    data->n1334 = 0;
    data->ll12C8 = 0;
    data->ll1338 = 0;
    data->n1340 = 0;
    sub_0000000140B8BDA0(data);
    return 0;
}
