// Returns, by value, an iterator 0x140B687D0 builds, advanced by 0x48 bytes.

struct sub_0000000140BA6A50_Iterator
{
    char* pPosition;                                 // +0x00

    sub_0000000140BA6A50_Iterator();   // 0x0000000140B687D0
};

struct sub_0000000140BA6A50_Owner
{
    sub_0000000140BA6A50_Iterator Get();
};

// 0x0000000140BA6A50
sub_0000000140BA6A50_Iterator sub_0000000140BA6A50_Owner::Get()
{
    sub_0000000140BA6A50_Iterator tIterator;
    tIterator.pPosition += 0x48;
    return tIterator;
}
