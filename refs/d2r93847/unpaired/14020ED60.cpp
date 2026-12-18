// 0x000000014020ED60  Source/D2Client/UI/LootFilterParser.cpp
// D2R-only (loot filter). Deserializes a loot filter profile from JSON text: parses the text into a rapidjson
// document (Fog's JSON parser, 0x140A0A9A0, "unknown file" as the name) and reads the profile from it
// (0x14020E8A0); logs when the text is not JSON. The document is rapidjson 1.1's GenericDocument with its
// MemoryPoolAllocator (64 KiB chunks) and a CrtAllocator stack of 1 KiB, built and destroyed inline.

typedef unsigned long long size_t;

void* operator new(size_t nSize);   // 0x000000014123AFD0
void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_0000000140A0A950_Free(void* pMemory);   // 0x0000000140A0A950
void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

namespace rapidjson
{
class CrtAllocator
{
public:
    static void Free(void* ptr)
    {
        sub_0000000140A0A950_Free(ptr);
    }
};

template <typename BaseAllocator = CrtAllocator>
class MemoryPoolAllocator
{
public:
    static const size_t kDefaultChunkCapacity = 64 * 1024;

    MemoryPoolAllocator(size_t chunkSize = kDefaultChunkCapacity, BaseAllocator* baseAllocator = 0)
        : chunkHead_(0), chunk_capacity_(chunkSize), userBuffer_(0), baseAllocator_(baseAllocator), ownBaseAllocator_(0)
    {
    }

    ~MemoryPoolAllocator()
    {
        Clear();
        delete ownBaseAllocator_;   // RAPIDJSON_DELETE
    }

    void Clear()
    {
        while (chunkHead_ && chunkHead_ != userBuffer_)
        {
            ChunkHeader* next = chunkHead_->next;
            baseAllocator_->Free(chunkHead_);
            chunkHead_ = next;
        }
        if (chunkHead_ && chunkHead_ == userBuffer_)
            chunkHead_->size = 0;
    }

private:
    struct ChunkHeader
    {
        size_t capacity;
        size_t size;
        ChunkHeader* next;
    };

    ChunkHeader* chunkHead_;                           // +0x00
    size_t chunk_capacity_;                            // +0x08
    void* userBuffer_;                                 // +0x10
    BaseAllocator* baseAllocator_;                     // +0x18
    BaseAllocator* ownBaseAllocator_;                  // +0x20
};

namespace internal
{
template <typename Allocator>
class Stack
{
public:
    Stack(Allocator* allocator, size_t stackCapacity)
        : allocator_(allocator), ownAllocator_(0), stack_(0), stackTop_(0), stackEnd_(0), initialCapacity_(stackCapacity)
    {
    }

    ~Stack()
    {
        Destroy();
    }

private:
    void Destroy()
    {
        Allocator::Free(stack_);
        delete ownAllocator_;   // RAPIDJSON_DELETE
    }

    Allocator* allocator_;                             // +0x00
    Allocator* ownAllocator_;                          // +0x08
    char* stack_;                                      // +0x10
    char* stackTop_;                                   // +0x18
    char* stackEnd_;                                   // +0x20
    size_t initialCapacity_;                           // +0x28
};
}   // namespace internal

struct ParseResult
{
    ParseResult() : code_(0), offset_(0)
    {
    }

    int code_;
    size_t offset_;
};

template <typename Allocator = MemoryPoolAllocator<>>
class GenericValue
{
public:
    GenericValue() : data_()
    {
    }

private:
    struct Data
    {
        char payload[14];
        unsigned short flags;
    };

    Data data_;                                        // +0x00
};

template <typename Allocator = MemoryPoolAllocator<>, typename StackAllocator = CrtAllocator>
class GenericDocument : public GenericValue<Allocator>
{
public:
    static const size_t kDefaultStackCapacity = 1024;

    explicit GenericDocument(Allocator* allocator = 0, size_t stackCapacity = kDefaultStackCapacity, StackAllocator* stackAllocator = 0)
        : allocator_(allocator), ownAllocator_(0), stack_(stackAllocator, stackCapacity), parseResult_()
    {
        if (!allocator_)
        {
            ownAllocator_ = allocator_ = new Allocator();   // RAPIDJSON_NEW(Allocator)()
        }
    }

    ~GenericDocument()
    {
        Destroy();
    }

private:
    void Destroy()
    {
        delete ownAllocator_;   // RAPIDJSON_DELETE(ownAllocator_)
    }

    Allocator* allocator_;                             // +0x10
    Allocator* ownAllocator_;                          // +0x18
    internal::Stack<StackAllocator> stack_;            // +0x20
    ParseResult parseResult_;                          // +0x50
};

typedef GenericDocument<> Document;
}   // namespace rapidjson

struct LootFilterText
{
    const char* pData;                                 // +0x00
    size_t nLength;                                    // +0x08
};

struct LootFilterProfile;

bool sub_0000000140A0A9A0_ParseJson(rapidjson::Document& document, const char* pData, size_t nLength, const char* szFileName);   // 0x0000000140A0A9A0
bool sub_000000014020E8A0_ReadProfile(rapidjson::Document& document, LootFilterProfile* pProfile);   // 0x000000014020E8A0

// 0x000000014020ED60
bool sub_000000014020ED60_DeserializeProfile(const LootFilterText* pText, LootFilterProfile* pProfile)
{
    bool bResult = false;
    rapidjson::Document document;
    if (sub_0000000140A0A9A0_ParseJson(document, pText->pData, pText->nLength, "unknown file"))
    {
        bResult = sub_000000014020E8A0_ReadProfile(document, pProfile);
    }
    else
    {
#line 271 "D2Client\\src\\UI\\LootFilterParser.cpp"
        sub_000000014123B050_Log("LootFilterParser", 3, __FILE__, __LINE__, "Failed to deserialize profile: Could not parse JSON Document");
    }
    return bResult;
}
