void* sub_00000001407C3B00(unsigned long long nBytes);   // 0x00000001407C3B00

// MSVC container proxy (checked-iterator builds): the owning container and its first iterator.
struct ContainerProxy_141533010
{
    void* pContainer;                       // 0x00
    void* pFirstIterator;                   // 0x08
};

// A 0x28-byte container whose first word is its proxy (deque layout: proxy, map, map size, offset, size).
struct Container_141533010
{
    ContainerProxy_141533010* pProxy;       // 0x00
    void* pMap;                             // 0x08
    unsigned long long nMapSize;            // 0x10
    unsigned long long nOffset;             // 0x18
    unsigned long long nSize;               // 0x20

    Container_141533010() : pProxy(nullptr), pMap(nullptr), nMapSize(0), nOffset(0), nSize(0)
    {
        ContainerProxy_141533010* pNew = (ContainerProxy_141533010*)sub_00000001407C3B00(sizeof(ContainerProxy_141533010));
        pNew->pFirstIterator = nullptr;
        pProxy = pNew;
        pNew->pContainer = this;
    }
};

// MSVC std::string layout without a proxy word of its own.
struct String_141533010
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    String_141533010()
    {
        nSize = 0;
        nCapacity = 0xF;
        aBuffer[0] = 0;
    }
};

struct Object_141533010
{
    Container_141533010 tFirst;             // 0x00
    Container_141533010 tSecond;            // 0x28
    String_141533010 tName;                 // 0x50
    char unk0x70[0x98 - 0x70];
    String_141533010 tText;                 // 0x98
    unsigned short nFlags;                  // 0xB8

    Object_141533010();
};

// 0x0000000141533010
Object_141533010::Object_141533010()
{
    nFlags = 1;
}
