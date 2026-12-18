// Constructor: mode 2, value 0xFF, the given id, everything else zero.

struct sub_0000000140382D00_Record
{
    int nMode;                                       // +0x00
    int nValue;                                      // +0x04
    short nId;                                       // +0x08
    short nUnknown0x0A;                              // +0x0A
    int nUnknown0x0C;                                // +0x0C

    sub_0000000140382D00_Record(short nNewId);
};

// 0x0000000140382D00
sub_0000000140382D00_Record::sub_0000000140382D00_Record(short nNewId)
    : nMode(2), nValue(0xFF), nId(nNewId), nUnknown0x0A(0), nUnknown0x0C(0)
{
}
