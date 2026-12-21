struct Unit {
    int type;
    int classId;
    unsigned char reserved[437];
    unsigned char tableIndex;
};
struct Record_14025BCE0 {
    unsigned char reserved[302];
    short wType;
};
struct ItemTypeRecord {
    unsigned char reserved[21];
    unsigned char field_15;
};
Record_14025BCE0* sub_000000014025BCE0(unsigned char, unsigned int); // 0x14025BCE0
ItemTypeRecord* sub_000000014026DAD0(unsigned char, int); // 0x14026DAD0
unsigned short sub_0000000140275C80(Unit* item);   // 0x0000000140275C80
int sub_00000001403CBA80(Unit* pItem, void* pArg);   // 0x00000001403CBA80
int sub_00000001403CC0F0(Unit* pItem, void* pArg);   // 0x00000001403CC0F0

// 0x00000001403CC810
int sub_00000001403CC810(Unit* item, void* pArg)
{
    if (!item || item->type != 4)
        return 0;
    Record_14025BCE0* record = sub_000000014025BCE0(item->tableIndex, item->classId);
    int type = -1;
    if (record)
        type = record->wType;
    ItemTypeRecord* data = sub_000000014026DAD0(item->tableIndex, type);
    if (!data || !data->field_15)
        return 0;
    if (sub_0000000140275C80(item) >= 1)
        return sub_00000001403CBA80(item, pArg);
    return sub_00000001403CC0F0(item, pArg);
}
