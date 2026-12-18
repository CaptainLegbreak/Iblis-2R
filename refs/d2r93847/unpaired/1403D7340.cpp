struct sub_00000001403D7340_Record
{
    char _unk0x00[0xA8];
    int nValue;                                      // +0xA8
};

sub_00000001403D7340_Record* sub_00000001401501A0(void* pObject);   // 0x00000001401501A0

// 0x00000001403D7340
int sub_00000001403D7340(void* pObject)
{
    sub_00000001403D7340_Record* pRecord = sub_00000001401501A0(pObject);
    if (!pRecord)
    {
        return 0;
    }

    return pRecord->nValue;
}
