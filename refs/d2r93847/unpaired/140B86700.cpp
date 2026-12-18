// Returns, by value, an iterator 0x140B687D0 builds, advanced by 0x58 bytes.

struct sub_0000000140B86700_Iterator
{
    char* pPosition;                                 // +0x00

    sub_0000000140B86700_Iterator();   // 0x0000000140B687D0
};

struct sub_0000000140B86700_Owner
{
    sub_0000000140B86700_Iterator Get();
};

// 0x0000000140B86700
sub_0000000140B86700_Iterator sub_0000000140B86700_Owner::Get()
{
    sub_0000000140B86700_Iterator tIterator;
    tIterator.pPosition += 0x58;
    return tIterator;
}
