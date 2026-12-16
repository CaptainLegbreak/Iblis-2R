
## 2r-s3jm (claude), 2026-12-16 11:36:38

# 0x1411BB770: protobuf serializer, repeated sub-message field 1 + unknown fields (2r-s3jm)

## Solved
- The two release `GOOGLE_DCHECK`s of `RepeatedPtrFieldBase::Get` give the original's ending (`call 0x140A6CCA0;
  add rsp,0x28; ret`) and its rbx/rsi save slots in the r8/r9 homes. The same change matched 0x1412778E0.
- The dropped rcx argument of 0x1411C27D0 is already in build/ltcg_dropped_args.json: declare all three parameters.

## What differs
Size is right (115 B after the dropped setup is removed), 16 bytes differ, first at +0xd. Only a register swap:
the original has this=rsi (saved in the prologue at +0x48) and the element byte offset=rdi (shrink-wrapped at +0x20);
ours has this=rdi and offset=rsi. i=rbx in both.

## Tried, same 16 bytes
Flat struct or RepeatedPtrFieldBase + template layers; items()/items_size()/unknown_fields() accessors; inline
WriteMessageNoVirtualToArray forwarder (also with its own DCHECK); inline loop helper taking the field by const&;
free function with pThis; const& local of the field; separate pOut local; one, two or three DCHECKs, also one on the
element; C++17; callee defined in-unit as static noinline with a stub body.
Worse: `n = items_size()` hoisted; unsigned index; uninitialised field-number argument.

## Next ideas
- 0x1411C27D0 is WriteMessageNoVirtualToArray with the sub-message's serializer inlined (183 B, fields 1-3 via
  0x14118E0E0, 0x140713C40, 0x140711FE0, unknown fields tail-jump). Defining it in-unit with its real body is untried.
- best.cpp is an unsigned-index variant that only scores well on raw size; start from the source below instead.

```cpp
// Writes every element of the message's repeated sub-message field, then any unknown fields it carries.
struct LogMessage
{
    LogMessage(int nLevel, const char* szFile, int nLine);
    ~LogMessage();
    LogMessage& operator<<(const char* szText);
    char aData[0x30];
};

struct LogFinisher
{
    void operator=(LogMessage& tMessage);
};

// protobuf's release GOOGLE_DCHECK: dead code whose temporaries still shape the frame.
#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct Sub_1411BB770;

struct Node_1411BB770
{
    void* p0;
    void* p8;
};

struct Metadata_1411BB770
{
    Node_1411BB770* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct RepeatedPtrFieldBase
{
    void* pArena;        // 0x00
    void** ppElements;   // 0x08
    int nSize;           // 0x10
    int nTotalSize;      // 0x14

    int size() const
    {
        return nSize;
    }

    template <typename T>
    const T& Get(int nIndex) const
    {
        GOOGLE_DCHECK((nIndex) >= (0));
        GOOGLE_DCHECK((nIndex) < (size()));
        return *static_cast<T*>(ppElements[nIndex]);
    }
};

template <typename T>
struct RepeatedPtrField : RepeatedPtrFieldBase
{
    const T& Get(int nIndex) const
    {
        return RepeatedPtrFieldBase::Get<T>(nIndex);
    }
};

unsigned char* sub_00000001411C27D0(int nField, const Sub_1411BB770& tMessage, unsigned char* pTarget);   // 0x00000001411C27D0

// protobuf's WireFormatLite::WriteMessageNoVirtualToArray, out of line at 0x1411C27D0 behind this inline forwarder.
template <typename T>
inline unsigned char* WriteMessageNoVirtualToArray(int nField, const T& tValue, unsigned char* pTarget)
{
    return sub_00000001411C27D0(nField, tValue, pTarget);
}

struct Message_1411BB770
{
    void* pVtbl;
    Metadata_1411BB770 tMetadata;       // 0x08
    RepeatedPtrField<Sub_1411BB770> tItems;  // 0x10

    const Metadata_1411BB770& unknown_fields() const
    {
        return tMetadata;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_1411BB770& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411BB770
unsigned char* Message_1411BB770::Serialize(unsigned char* pTarget)
{
    for (int i = 0; i < items_size(); i++)
        pTarget = sub_00000001411C27D0(1, items(i), pTarget);
    if (unknown_fields().HasFields())
        return unknown_fields().Get(pTarget);
    return pTarget;
}
```
