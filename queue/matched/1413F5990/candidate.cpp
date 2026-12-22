#include <type_traits>
// Source by chat 2r-l7c7 (claude-cloud7), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// a lite protobuf parser: unknowns go to a CodedOutput string stream (layout as in the verified 0x1413B8870)
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/io/coded_stream_ltcg.h"

// the string output stream's function table
extern const void* const g_00000001417708F0[]; // 0x00000001417708F0

typedef bool (*OutputNext_1413D2BF0)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_1413D2BF0)(void* pStream, int nCount);

struct StringOutput_1413D2BF0
{
    const void* const* pVtbl;
    void* pTarget;
};

// The varint fallback (middleware), defined here as LTCG saw it: callers keep values in r8-r10 across it.
// 0x0000000140A6B9B0
static __declspec(noinline) unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget)
{
    pTarget[0] = (unsigned char)(nValue | 0x80);
    if (nValue >= (1 << 7))
    {
        pTarget[1] = (unsigned char)((nValue >> 7) | 0x80);
        if (nValue >= (1 << 14))
        {
            pTarget[2] = (unsigned char)((nValue >> 14) | 0x80);
            if (nValue >= (1 << 21))
            {
                pTarget[3] = (unsigned char)((nValue >> 21) | 0x80);
                if (nValue >= (1 << 28))
                {
                    pTarget[4] = (unsigned char)(nValue >> 28);
                    return pTarget + 5;
                }
                pTarget[3] &= 0x7F;
                return pTarget + 4;
            }
            pTarget[2] &= 0x7F;
            return pTarget + 3;
        }
        pTarget[1] &= 0x7F;
        return pTarget + 2;
    }
    pTarget[0] &= 0x7F;
    return pTarget + 1;
}

void sub_0000000140A6B840(void* pTarget, void* pData, int nSize); // 0x0000000140A6B840

struct CodedOutput_1413D2BF0
{
    StringOutput_1413D2BF0* pOutput; // 0x00
    unsigned char* pBuffer;          // 0x08
    int nBufferSize;                 // 0x10
    int nTotalBytes;                 // 0x14
    bool bHadError;                  // 0x18
    bool bAliasing;                  // 0x19

    CodedOutput_1413D2BF0(StringOutput_1413D2BF0* pStream)
        : pOutput(pStream), pBuffer(nullptr), nBufferSize(0), nTotalBytes(0), bHadError(false), bAliasing(false)
    {
        Refresh();
        bHadError = false;
    }
    ~CodedOutput_1413D2BF0()
    {
        if (nBufferSize > 0)
            ((OutputBackUp_1413D2BF0)pOutput->pVtbl[2])(pOutput, nBufferSize);
    }
    // CodedOutputStream::WriteVarint32
    __forceinline void WriteVarint32(unsigned int nValue)
    {
        if (nBufferSize >= 5)
        {
            unsigned char* pTarget = pBuffer;
            unsigned char* pEnd = sub_0000000140A6B9B0(nValue, pTarget);
            int nSize = (int)(pEnd - pTarget);
            pBuffer += nSize;
            nBufferSize -= nSize;
        }
        else
        {
            unsigned char aBytes[5];
            int nSize = 0;
            while (nValue > 0x7F)
            {
                aBytes[nSize++] = ((unsigned char)nValue & 0x7F) | 0x80;
                nValue >>= 7;
            }
            aBytes[nSize++] = (unsigned char)nValue & 0x7F;
            sub_0000000140A6B840(this, aBytes, nSize);
        }
    }
    void Refresh()
    {
        void* pData;
        OutputNext_1413D2BF0 pfNext = (OutputNext_1413D2BF0)pOutput->pVtbl[1];
        if (pfNext(pOutput, &pData, &nBufferSize))
        {
            pBuffer = (unsigned char*)pData;
            nTotalBytes += nBufferSize;
        }
        else
        {
            pBuffer = nullptr;
            nBufferSize = 0;
        }
    }
};

bool sub_0000000140A7C0B0(::google::protobuf::io::CodedInputStream* pInput, unsigned int nTag, CodedOutput_1413D2BF0* pUnknown); // 0x0000000140A7C0B0

class Message_1413D2BF0;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements; // 0x00
    int nSize;         // 0x08
    int nAllocated;    // 0x0C
    int nCapacity;     // 0x10
};
bool sub_00000001413F6D60(::google::protobuf::io::CodedInputStream* input, Message_1413D2BF0* value); // 0x00000001413F6D60
Message_1413D2BF0* sub_0000000140C7BBE0(RepeatedPtrField_14015C740* pField);                          // 0x0000000140C7BBE0
// iblis: differs this unit only sees the part of the type it uses

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value); // 0x0000000140711F50
// field 1's enum: values 1, 2, 3
inline bool Message_1413F5990_Field1_IsValid(int value)
{
    switch (value)
    {
    case 1:
    case 2:
    case 3:
        return true;
    default:
        return false;
    }
}

struct Message_1413F5990
{
    const void* pVtbl;
    void* pMetadata;
    char pad10[0x20];
    unsigned int _has_bits_[1];
    int _cached_size_;
    ::google::protobuf::string* field2_; // 0x38
    RepeatedPtrField_14015C740 field3_;  // 0x40
    int field1_;                         // 0x58
    ::google::protobuf::uint32 field5_;  // 0x5c
    ::google::protobuf::string* field4_; // 0x60
    inline void set_has_field1()
    {
        _has_bits_[0] |= 0x00000001u;
    }
    inline void set_field1(int value)
    {
        set_has_field1();
        field1_ = value;
    }
    inline void set_has_field2()
    {
        _has_bits_[0] |= 0x00000002u;
    }
    inline ::google::protobuf::string* mutable_field2()
    {
        set_has_field2();
        if (field2_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited())
        {
            void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
            field2_ = pMemory == NULL ? NULL : new (pMemory)::google::protobuf::string;
        }
        return field2_;
    }
    inline Message_1413D2BF0* add_field3()
    {
        return sub_0000000140C7BBE0(&field3_);
    }
    inline void set_has_field4()
    {
        _has_bits_[0] |= 0x00000008u;
    }
    inline ::google::protobuf::string* mutable_field4()
    {
        set_has_field4();
        if (field4_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited())
        {
            void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
            field4_ = pMemory == NULL ? NULL : new (pMemory)::google::protobuf::string;
        }
        return field4_;
    }
    inline void set_has_field5()
    {
        _has_bits_[0] |= 0x00000010u;
    }
};

// 0x00000001413F5990
bool sub_00000001413F5990(Message_1413F5990* pThis, ::google::protobuf::io::CodedInputStream* input)
{
    StringOutput_1413D2BF0 tUnknownString;
    tUnknownString.pVtbl = g_00000001417708F0;
    // non-original: a volatile store, which keeps its place and its register
    *(std::remove_reference_t<decltype((tUnknownString.pTarget))> volatile*)&tUnknownString.pTarget = &pThis->pMetadata;
    CodedOutput_1413D2BF0 tUnknown(&tUnknownString);
#define DO_(EXPRESSION) \
    if (!(EXPRESSION))  \
    goto failure
    ::google::protobuf::uint32 tag;
    for (;;)
    {
        ::std::pair<::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
        tag = p.first;
        if (!p.second)
            goto handle_unusual;
        switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag))
        {
        // optional enum field1 = 1;
        case 1:
        {
            if (tag == 8)
            {
                int value;
                DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                     int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                    input, &value)));
                if (Message_1413F5990_Field1_IsValid(value))
                {
                    pThis->set_field1(value);
                }
                else
                {
                    tUnknown.WriteVarint32(8);
                    tUnknown.WriteVarint32(value);
                }
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(18))
                goto parse_field2;
            break;
        }

        // optional string field2 = 2;
        case 2:
        {
            if (tag == 18)
            {
            parse_field2:
                DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                    input, pThis->mutable_field2()));
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(26))
                goto parse_field3;
            break;
        }

        // repeated Message_1413D2BF0 field3 = 3;
        case 3:
        {
            if (tag == 26)
            {
            parse_field3:
                DO_(sub_00000001413F6D60(input, pThis->add_field3()));
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(26))
                goto parse_field3;
            if (input->ExpectTag(34))
                goto parse_field4;
            break;
        }

        // optional bytes field4 = 4;
        case 4:
        {
            if (tag == 34)
            {
            parse_field4:
                DO_(::google::protobuf::internal::WireFormatLite::ReadBytes(
                    input, pThis->mutable_field4()));
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(40))
                goto parse_field5;
            break;
        }

        // optional uint32 field5 = 5;
        case 5:
        {
            if (tag == 40)
            {
            parse_field5:
                DO_((sub_0000000140711F50(input, &pThis->field5_)));
                pThis->set_has_field5();
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectAtEnd())
                goto success;
            break;
        }

        default:
        {
        handle_unusual:
            if (tag == 0 ||
                ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
                    ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP)
            {
                goto success;
            }
            DO_(sub_0000000140A7C0B0(input, tag, &tUnknown));
            break;
        }
        }
    }
success:
    return true;
failure:
    return false;
#undef DO_
}
