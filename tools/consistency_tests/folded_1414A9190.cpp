// Json::Value::setComment from the published source of JsonCpp 0.5.0 (src/lib_json/json_value.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its class is Json::Value; the names here are the ones the other units use.
// iblis: eh:sc

#include <cstring>
#include <string>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// The game's operator new, inlined everywhere by link-time code generation.
inline void* __cdecl operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
inline void* __cdecl operator new[](size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
void __cdecl operator delete(void* pMemory) noexcept;   // 0x00000001405462D0
// The game's operator delete[] has the same body, so the linker kept one copy of the two.
void __cdecl operator delete[](void* pMemory) noexcept;   // 0x00000001405462D0

enum CommentPlacement
{
    commentBefore = 0,
    commentAfterOnSameLine,
    commentAfter,
    numberOfCommentPlacement
};

class JsonValue_1412DD920
{
public:
    void setComment(const std::string& comment, CommentPlacement placement);
    // It stands out of line in the library; the compiler inlined it here.
    __forceinline void setComment(const char* comment, CommentPlacement placement)
    {
        if (!comments_)
            comments_ = new CommentInfo[numberOfCommentPlacement];
        comments_[placement].setComment(comment);
    }

private:
    struct CommentInfo
    {
        CommentInfo();   // 0x0000000140772850
        ~CommentInfo();   // 0x00000001414A7E70

        void setComment(const char* text);   // 0x00000001414A7EA0

        char* comment_;
    };

    unsigned long long value_;   // 0x00
    int type_ : 8;               // 0x08
    int allocated_ : 1;
    CommentInfo* comments_;      // 0x10
};

// 0x00000001414A9190
void JsonValue_1412DD920::setComment(const std::string& comment, CommentPlacement placement)
{
   setComment(comment.c_str(), placement);
}
