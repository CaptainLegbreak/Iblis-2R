// Returns a 14-byte record (2-byte packing) of type 1 carrying the byte at +0x20; a member function returns a class through rdx.

#pragma pack(push, 2)
struct sub_0000000140933730_Record
{
    int nType;                      // +0x00
    unsigned char nValue;           // +0x04
    unsigned char unk0x05[3];       // +0x05
    int nExtra;                     // +0x08
    unsigned short wExtra;          // +0x0C
};
#pragma pack(pop)

class sub_0000000140933730_Owner
{
public:
    sub_0000000140933730_Record Get() const;

    char unk0x00[0x20];
    unsigned char m_nValue;         // +0x20
};

// 0x0000000140933730
sub_0000000140933730_Record sub_0000000140933730_Owner::Get() const
{
    sub_0000000140933730_Record record = {};
    [&]() { record.nType = 1; }();
    record.nValue = m_nValue;
    return record;
}
