// Written from the Debug code by contrib/translate.py; names without a source are placeholders.

struct Object_1403A9280;
struct Object_1403A9280
{
    unsigned int n00;                   // 0x00
    unsigned int n04;                   // 0x04
    int n08;                            // 0x08
};


// 0x00000001403A9280
unsigned int SEED_RollRandomNumber(Object_1403A9280* pArg1)
{
    unsigned long long pLocal1 = ((unsigned long long)pArg1->n00 * 0x6AC690C5 + (unsigned long long)pArg1->n04);
    pArg1->n04 = *(unsigned int*)((char*)&pLocal1 + 4);
    pArg1->n00 = *(unsigned int*)((char*)&pLocal1 + 0);
    return pArg1->n00;
}
