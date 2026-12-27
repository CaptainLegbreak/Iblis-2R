// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.

struct Object_142CA0A10;
struct Object_142CA0A10
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
    char _unk0x09[0xF];
    unsigned char n18;                      // 0x18
    char _unk0x19[0xF];
    unsigned char n28;                      // 0x28
    char _unk0x29[0x2F];
    unsigned char n58;                      // 0x58
    char _unk0x59[0x7];
    unsigned char n60;                      // 0x60
    char _unk0x61[0x7];
    unsigned char n68;                      // 0x68
    char _unk0x69[0x77];
    unsigned char nE0;                      // 0xE0
    char _unk0xE1[0x39F];
    unsigned char n488;                     // 0x480
    char _unk0x489[0x3AF];
    unsigned char n838;                     // 0x830
    char _unk0x839[0x3A7];
    unsigned char nBE0;                     // 0xBD8
    char _unk0xBE1[0x3A7];
    unsigned char nF88;                     // 0xF80
    char _unk0xF89[0x3A7];
    unsigned char n1330;                    // 0x1328
    char _unk0x1331[0xEAF];
    unsigned char n21E0;                    // 0x21D8
};

void VectorDestructorIterator(void*, unsigned long long, unsigned long long, void(*)(void*));   // 0x000000014033B9D0
void sub_00000001410668D0(void*);   // 0x00000001410668D0
void sub_0000000142B6E870(void*);   // 0x0000000142B6E870
void sub_0000000142B6E9B0(void*);   // 0x0000000142B6E9B0
// iblis: differs a destructor, called for a part of the object
void sub_0000000142C9FEA0(void*);   // 0x0000000142C9FEA0
void sub_0000000142CA0E20(void*);   // 0x0000000142CA0E20

// 0x0000000142CA0A10
void sub_0000000142CA0A10(Object_142CA0A10* pArg1)
{
    sub_00000001410668D0(&pArg1->n21E0);
    VectorDestructorIterator(&pArg1->n1330, 936, 4, (void(*)(void*))sub_0000000142CA0E20);
    sub_0000000142CA0E20(&pArg1->nF88);
    sub_0000000142CA0E20(&pArg1->nBE0);
    sub_0000000142CA0E20(&pArg1->n838);
    sub_0000000142CA0E20(&pArg1->n488);
    sub_0000000142CA0E20(&pArg1->nE0);
    VectorDestructorIterator(&pArg1->n68, 8, 3, (void(*)(void*))sub_0000000142B6E870);
    sub_0000000142B6E870(&pArg1->n60);
    sub_0000000142B6E870(&pArg1->n58);
    VectorDestructorIterator(&pArg1->n28, 16, 3, (void(*)(void*))sub_0000000142B6E9B0);
    sub_0000000142B6E9B0(&pArg1->n18);
    sub_0000000142B6E9B0(&pArg1->n08);
    sub_0000000142C9FEA0(pArg1);
}
