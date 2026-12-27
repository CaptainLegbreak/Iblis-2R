// Written from the Debug code by contrib/translate.py; names without a source are placeholders.
#include <xmmintrin.h>

struct Object_142C973B0;
struct Object_142C97530;
struct Object_142C97530
{
    void* p00;                          // 0x00
    unsigned char n08;                  // 0x08
    char _unk0x09[0xF];
    unsigned char n18;                  // 0x18
    char _unk0x19[0xF];
    unsigned char n28;                  // 0x28
    char _unk0x29[0x2F];
    unsigned char n58;                  // 0x58
    char _unk0x59[0x7];
    unsigned char n60;                  // 0x60
    char _unk0x61[0x7];
    unsigned char n68;                  // 0x68
    char _unk0x69[0x17];
    void* p80;                          // 0x80
    void* p88;                          // 0x88
    char _unk0x90[0x30];
    void* pC0;                          // 0xC0
    void* pC8;                          // 0xC8
    void* pD0;                          // 0xD0
    void* pD8;                          // 0xD8
    unsigned char nE0;                  // 0xE0
    char _unk0xE1[0x39F];
    unsigned char n488;                 // 0x480
    char _unk0x489[0x3A7];
    void* p830;                         // 0x828
    unsigned char n838;                 // 0x830
    char _unk0x839[0x3A7];
    unsigned char nBE0;                 // 0xBD8
    char _unk0xBE1[0x3A7];
    unsigned char nF88;                 // 0xF80
    char _unk0xF89[0x3A7];
    unsigned char n1330;                // 0x1328
    char _unk0x1331[0xE9F];
    int n21D0;                          // 0x21C8
    char _unk0x21D4[0x4];
    void* p21D8;                        // 0x21D0
    unsigned char n21E0;                // 0x21D8
    char _unk0x21E1[0xF];
    unsigned char n21F0;                // 0x21E8
    char _unk0x21F1[0x4F];
    __m128 n2240;                       // 0x2238
    int n2250;                          // 0x2248
};

extern __m128 g_000000014797B200;   // 0x000000014797B200
extern char g_00000001479BD788[];   // 0x00000001479BD788
void VectorConstructorIterator(long long, long long, long long, void(*)(void*));   // 0x000000014033B950
void* sub_0000000142B6DCD0(void*, void*);   // 0x0000000142B6DCD0
void* sub_0000000142B6DDA0(void*);   // 0x0000000142B6DDA0
void* sub_0000000142C86F30(void*, void*);   // 0x0000000142C86F30
void* sub_0000000142C86F80(void*);   // 0x0000000142C86F80
void* sub_0000000142C87010(void*);   // 0x0000000142C87010
void* sub_0000000142C968C0(void*);   // 0x0000000142C968C0
void* sub_0000000142C973B0(Object_142C973B0*);   // 0x0000000142C973B0
void* sub_0000000142C98010(void*);   // 0x0000000142C98010

// 0x0000000142C97530
void* sub_0000000142C97530(Object_142C97530* pArg1)
{
    sub_0000000142C968C0(pArg1);
    pArg1->p00 = g_00000001479BD788;
    void* pLocal1 = &pArg1->n08;
    sub_0000000142B6DCD0(pLocal1, 0);
    void* pLocal2 = &pArg1->n18;
    sub_0000000142B6DCD0(pLocal2, 0);
    VectorConstructorIterator((long long)(&pArg1->n28), 16, 3, (void(*)(void*))sub_0000000142B6DDA0);
    void* pLocal3 = &pArg1->n58;
    sub_0000000142C86F30(pLocal3, 0);
    void* pLocal4 = &pArg1->n60;
    sub_0000000142C86F30(pLocal4, 0);
    VectorConstructorIterator((long long)(&pArg1->n68), 8, 3, (void(*)(void*))sub_0000000142C86F80);
    pArg1->p80 = 0;
    pArg1->p88 = 0;
    pArg1->pC0 = 0;
    pArg1->pC8 = 0;
    pArg1->pD0 = 0;
    pArg1->pD8 = 0;
    sub_0000000142C98010(&pArg1->nE0);
    sub_0000000142C98010(&pArg1->n488);
    pArg1->p830 = 0;
    sub_0000000142C98010(&pArg1->n838);
    sub_0000000142C98010(&pArg1->nBE0);
    sub_0000000142C98010(&pArg1->nF88);
    VectorConstructorIterator((long long)(&pArg1->n1330), 936, 4, (void(*)(void*))sub_0000000142C98010);
    pArg1->n21D0 = 0;
    pArg1->p21D8 = 0;
    sub_0000000142C87010(&pArg1->n21E0);
    sub_0000000142C973B0((Object_142C973B0*)(&pArg1->n21F0));
    pArg1->n2240 = g_000000014797B200;
    pArg1->n2250 = 0;
    return pArg1;
}
