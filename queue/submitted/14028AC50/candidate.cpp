struct ItemData {
    int quality;
    unsigned char reserved[48];
    int fileIndex;
};
struct Unit {
    int type;
    int classId;
    unsigned char reserved[8];
    ItemData* data;
    unsigned char padding[421];
    unsigned char tableIndex;
};
struct D2ItemsTxt {
    unsigned char reserved[440];
    int field_1B8;
};
struct UniqueRecord {
    unsigned char reserved[344];
    int field_158;
};
struct SetRecord {
    unsigned char reserved[456];
    int field_1C8;
};
D2ItemsTxt* sub_000000014025BCE0(unsigned char, int); // 0x14025BCE0
UniqueRecord* sub_000000014009A910(unsigned char, int); // 0x14009A910
int sub_0000000140273B40(Unit*); // 0x140273B40
SetRecord* sub_000000014009A8A0(unsigned char, int); // 0x14009A8A0

// 0x14028AC50
int sub_000000014028AC50(Unit* item)
{
    D2ItemsTxt* base = sub_000000014025BCE0(item ? item->tableIndex : 0, !item ? 0xffffffffu : item->classId);
    if (base && base->field_1B8 > 0)
        return base->field_1B8;
    if (!item || item->type != 4 || !item->data)
        return 0;
    switch (item->data->quality) {
    case 5: {
        int id = sub_0000000140273B40(item);
        SetRecord* record = sub_000000014009A8A0(item->tableIndex, id);
        if (record)
            return record->field_1C8;
        break;
    }
    case 7: {
        UniqueRecord* record = sub_000000014009A910(item->tableIndex, item->data->fileIndex);
        if (record)
            return record->field_158;
        break;
    }
    }
    return 0;
}
