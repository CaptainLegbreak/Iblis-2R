// RapidJSON Writer::Prefix (writer.h): the separator before a value, and the root flag.

typedef unsigned long long size_t;

// internal::Stack<CrtAllocator>'s fields.
struct Stack_140C27910
{
    void* allocator_;          // 0x00
    void* ownAllocator_;       // 0x08
    char* stack_;              // 0x10
    char* stackTop_;           // 0x18
    char* stackEnd_;           // 0x20
    size_t initialCapacity_;   // 0x28
};

// The Stack<CrtAllocator>::Expand<char> instance.
void sub_0000000140097640(Stack_140C27910* pStack, size_t nCount);   // 0x0000000140097640

struct StringBuffer_140C27910
{
    Stack_140C27910 stack_;

    // RAPIDJSON_FORCEINLINE, as on Stack::Push
    __forceinline void Put(char c)
    {
        if ((long long)sizeof(char) > stack_.stackEnd_ - stack_.stackTop_)
            sub_0000000140097640(&stack_, 1);
        char* ret = stack_.stackTop_;
        stack_.stackTop_ += sizeof(char);
        *ret = c;
    }
};

struct Level_140C27910
{
    size_t valueCount;   // 0x00
    bool inArray;        // 0x08
};

struct Writer_140C27910
{
    StringBuffer_140C27910* os_;    // 0x00
    void* levelAllocator_;          // 0x08
    void* levelOwnAllocator_;       // 0x10
    char* levelStack_;              // 0x18
    char* levelStackTop_;           // 0x20
    char* levelStackEnd_;           // 0x28
    size_t levelInitialCapacity_;   // 0x30
    int maxDecimalPlaces_;          // 0x38
    bool hasRoot_;                  // 0x3C

    void Prefix(int type);
};

// 0x0000000140C27910
void Writer_140C27910::Prefix(int type)
{
    (void)type;
    if (levelStackTop_ != levelStack_)
    {
        Level_140C27910* level = (Level_140C27910*)levelStackTop_ - 1;
        if (level->valueCount > 0)
        {
            if (level->inArray)
                os_->Put(',');
            else
                os_->Put((level->valueCount % 2 == 0) ? ',' : ':');
        }
        level->valueCount++;
    }
    else
    {
        hasRoot_ = true;
    }
}
