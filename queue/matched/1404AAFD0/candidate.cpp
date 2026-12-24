// Constructor of an object with an inline 0x200-byte buffer: the array points at its own storage (top bit of the capacity = not owned), then the rest is set up.
void sub_00000001400E9180(void* pObject);   // 0x00000001400E9180

struct sub_00000001404AAFD0_Object
{
    char* pData;                      // +0x000
    unsigned long long nSize;         // +0x008
    unsigned long long nCapacity;     // +0x010
    char aStorage[0x200];             // +0x018
    bool bInline;                     // +0x218

    sub_00000001404AAFD0_Object();
};

// 0x00000001404AAFD0
sub_00000001404AAFD0_Object::sub_00000001404AAFD0_Object()
{
    bInline = true;
    pData = aStorage;
    nSize = 0;
    nCapacity = 0x8000000000000200ull;
    sub_00000001400E9180(this);
}
