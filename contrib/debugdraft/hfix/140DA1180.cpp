// Written from the Debug code by contrib/translate.py; names without a source are placeholders.

struct D2GameStrc;
struct Object_140DA2E00;
struct UNIT;
struct Object_140DA1180;
struct Object_140DA1180_1;
struct Object_140DA1180
{
    char _unk0x00[0x21D8];
    void* p21E0;                        // 0x21D8
};
struct Object_140DA1180_1
{
    char _unk0x00[0x30];
    unsigned char n30;                  // 0x30
};

UNIT* SUNIT_IterateUnitsOfType(D2GameStrc*, int, void*, int(*)(D2GameStrc*,UNIT*,void*));   // 0x0000000140C9B880
int sub_0000000140DA2E00(Object_140DA2E00*, void*, void*);   // 0x0000000140DA2E00

// 0x0000000140DA1180
void* QUESTS_TriggerFX(Object_140DA1180* pArg1, unsigned char nArg2)
{
    Object_140DA1180_1* pLocal1 = (Object_140DA1180_1*)pArg1->p21E0;
    pLocal1->n30 = nArg2;
    return SUNIT_IterateUnitsOfType((D2GameStrc*)pArg1, 0, 0, (int(*)(D2GameStrc*,UNIT*,void*))sub_0000000140DA2E00);
}
