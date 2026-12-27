// The Debug build's source for this function (Iblis-2R-Debug 0x1435D8210) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include <new>
struct Rel_Place {};
__forceinline void* operator new(unsigned long long, Rel_Place, void* p) { return p; }
__forceinline void operator delete(void*, Rel_Place, void*) {}
namespace dbg_14355F500 {
static __forceinline int sub_000000014355F500(char* pThis)
{
    return *(int*)(pThis + 16);
}

}
namespace dbg_1435DA2F0 {
static __forceinline long long sub_00000001435DA2F0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
#define BC_ASSERT(...) ((void)0)
enum class ReadState : unsigned char { None = 0 };
struct Span { unsigned int offset; unsigned int size; };
struct ReadCtx { char _unk0x00[8]; unsigned int offset; unsigned int size; char _unk0x10[8]; char* key; };
typedef void (*ReadDoneFn)(ReadCtx* ctx, unsigned char state);
struct WriteRequest_140ADBC80;
void sub_0000000140ADBC80(WriteRequest_140ADBC80*, unsigned char);   // 0x0000000140ADBC80
struct IReader
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual ReadState Read(void* slot, void* key, unsigned long long offset, unsigned int size, ReadDoneFn fn, ReadCtx* ctx) = 0;
};
// takes a finished read's key out of the owner's memory block
struct Owner_140AB8630
{
    void sub_0000000140AB8630(char* pMemory);   // 0x0000000140AB8630
};
struct Client { char _unk0x00[0x890]; Owner_140AB8630 m_keys; char _unk0x891[0x167]; IReader* m_reader; };
struct Buffer { char _unk0x00[8]; void* m_data; unsigned int m_size;
    __forceinline void* data() { return (void*)(unsigned long long)dbg_1435DA2F0::sub_00000001435DA2F0((char*)this); }
    __forceinline unsigned int size() { return (unsigned int)dbg_14355F500::sub_000000014355F500((char*)this); }
};
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
struct FileStreamer
{
    char _unk0x00[0x18]; Buffer m_buffer; char m_pending[0xC0]; Client* m_client; char m_file[0x14]; Span m_requestedSpan; char _unk0x114[0x44];
    void (*m_callback)(void* param, ReadState ok, void* data, unsigned int size); void* m_param; char _unk0x168[0xC]; ReadState m_ok; int m_activeOps;
    __forceinline void AddPending(ReadCtx* ctx)
    {
        m_client->m_keys.sub_0000000140AB8630(ctx->key);
        --m_activeOps;
        sub_0000000140B4DDE0(m_pending, (char*)ctx);
    }
    bool CheckFinished();   // 0x0000000140ADBE10
    void StartRead(ReadCtx* ctx);
};
// 0x0000000140ADBBB0
void FileStreamer::StartRead(ReadCtx* ctx)
{
    BC_ASSERT(ctx->offset >= m_requestedSpan.offset);
    BC_ASSERT(ctx->offset + ctx->size <= m_requestedSpan.offset + m_requestedSpan.size);
    ReadState ok = m_client->m_reader->Read(m_file, ctx->key, ctx->offset, ctx->size, (ReadDoneFn)sub_0000000140ADBC80, ctx);
    if (ok != ReadState::None)
    {
        AddPending(ctx);
        m_ok = ok;
        if (CheckFinished() && m_callback)
            m_callback(m_param, m_ok, m_buffer.data(), m_buffer.size());
    }
}
