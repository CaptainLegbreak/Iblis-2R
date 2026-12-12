// Constructor of an object with an inline 0x200-byte buffer: the array points at its own storage (top bit of the capacity = not owned), then the rest is set up.
void sub_0000000140105830(void* pObject);   // 0x0000000140105830

struct sub_0000000140519360_Object
{
    char* pData;                      // +0x000
    unsigned long long nSize;         // +0x008
    unsigned long long nCapacity;     // +0x010
    char aStorage[0x200];             // +0x018
    bool bInline;                     // +0x218

    sub_0000000140519360_Object();
};

// 0x0000000140519360
sub_0000000140519360_Object::sub_0000000140519360_Object()
{
    bInline = true;
    pData = aStorage;
    nSize = 0;
    nCapacity = 0x8000000000000200ull;
    sub_0000000140105830(this);
}
