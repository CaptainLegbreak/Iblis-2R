void* sub_0000000140752F30(unsigned long long nBytes);   // 0x0000000140752F30

// MSVC container proxy (checked-iterator builds): the owning container and its first iterator.
struct ContainerProxy_1414A49D0
{
    void* pContainer;                       // 0x00
    void* pFirstIterator;                   // 0x08
};

// A 0x28-byte container whose first word is its proxy (deque layout: proxy, map, map size, offset, size).
struct Container_1414A49D0
{
    ContainerProxy_1414A49D0* pProxy;       // 0x00
    void* pMap;                             // 0x08
    unsigned long long nMapSize;            // 0x10
    unsigned long long nOffset;             // 0x18
    unsigned long long nSize;               // 0x20

    Container_1414A49D0() : pProxy(nullptr), pMap(nullptr), nMapSize(0), nOffset(0), nSize(0)
    {
        ContainerProxy_1414A49D0* pNew = (ContainerProxy_1414A49D0*)sub_0000000140752F30(sizeof(ContainerProxy_1414A49D0));
        pNew->pFirstIterator = nullptr;
        pProxy = pNew;
        pNew->pContainer = this;
    }
};

// MSVC std::string layout without a proxy word of its own.
struct String_1414A49D0
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    String_1414A49D0()
    {
        nSize = 0;
        nCapacity = 0xF;
        aBuffer[0] = 0;
    }
};

struct Object_1414A49D0
{
    Container_1414A49D0 tFirst;             // 0x00
    Container_1414A49D0 tSecond;            // 0x28
    String_1414A49D0 tName;                 // 0x50
    char unk0x70[0x98 - 0x70];
    String_1414A49D0 tText;                 // 0x98
    unsigned short nFlags;                  // 0xB8

    Object_1414A49D0();
};

// 0x00000001414A49D0
Object_1414A49D0::Object_1414A49D0()
{
    nFlags = 1;
}
