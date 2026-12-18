struct D2StatListStrc;
int STATLIST_GetStatValue(unsigned char, D2StatListStrc*, int, unsigned short); // 0x00000001402F5DF0
void STATLIST_SetStatIfListIsValid(unsigned char, D2StatListStrc*, int, int, unsigned short); // 0x00000001402F7C00
// 0x000000014051EDE0
unsigned short sub_000000014051EDE0(unsigned char table, D2StatListStrc* list, int compare, int value)
{
    const long long stat = STATLIST_GetStatValue(table, list, 0x54, 0);
    const long long wanted = compare;
    unsigned short count = static_cast<unsigned short>(STATLIST_GetStatValue(table, list, 0x163, 0));
    for (unsigned short layer = count; layer; --layer)
    {
        if (stat == wanted)
        {
            if (STATLIST_GetStatValue(table, list, 0x54, layer) == value)
                return 0;
        }
        else
        {
            STATLIST_SetStatIfListIsValid(table, list, 0x54, 0, layer);
            --count;
        }
    }
    return count + 1;
}
