// Written from the Debug code by contrib/translate.py; names without a source are placeholders.

struct D2ClientStrc;
struct D2GameStrc;
struct UNIT;
struct Object_140DA2E00;
struct Object_140DA2E00_1;
struct Object_140DA2E00
{
    char _unk0x00[0x21D8];
    void* p21E0;                        // 0x21D8
};
struct Object_140DA2E00_1
{
    char _unk0x00[0x30];
    unsigned char n30;                  // 0x30
};

void sub_0000000140C77B60(D2ClientStrc*, void*);   // 0x0000000140C77B60
D2ClientStrc* UnitGetClient(UNIT*);   // 0x0000000140C99910
void QUESTS_UpdatePlayerFlags(D2GameStrc*, UNIT*);   // 0x0000000140DA0FE0

// 0x0000000140DA2E00
int sub_0000000140DA2E00(Object_140DA2E00* pArg1, void* pArg2, void* pArg3)
{
    Object_140DA2E00_1* pLocal1 = (Object_140DA2E00_1*)pArg1->p21E0;
    unsigned char nLocal2 = 137;
    unsigned char nLocal3 = pLocal1->n30;
    QUESTS_UpdatePlayerFlags((D2GameStrc*)pArg1, (UNIT*)pArg2);
    sub_0000000140C77B60(UnitGetClient((UNIT*)pArg2), &nLocal2);
    return 0;
}
