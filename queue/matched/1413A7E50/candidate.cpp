// 0x00000001413A7E50  initialises a record: empty strings and zeroes

struct sub_00000001413A7E50_Record
{
    void* p00;              // 0x00
    const char* sz08;       // 0x08
    void* p10;              // 0x10
    void* p18;              // 0x18
    void* p20;              // 0x20
    const char* sz28;       // 0x28
    const char* sz30;       // 0x30
    void* p38;              // 0x38
    void* p40;              // 0x40
    const char* sz48;       // 0x48
    const char* sz50;       // 0x50
};

// 0x00000001413A7E50
void sub_00000001413A7E50(sub_00000001413A7E50_Record* pRecord)
{
    pRecord->p00 = nullptr;
    pRecord->sz08 = "";
    pRecord->p10 = nullptr;
    pRecord->p18 = nullptr;
    pRecord->p20 = nullptr;
    pRecord->sz28 = "";
    pRecord->sz30 = "";
    pRecord->p38 = nullptr;
    pRecord->p40 = nullptr;
    pRecord->sz50 = "";
    pRecord->sz48 = "";
}
