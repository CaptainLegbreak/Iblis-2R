#include <type_traits>
// Source by chat 2r-8osc (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// A protobuf 2.6 lite message's MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/message.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
// the varint and limit functions of coded_stream.cc are inlined at every sub-message here
#define inline __forceinline
#include "google/protobuf/io/coded_stream_ltcg.h"
#undef inline
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include <assert.h>

::google::protobuf::string* sub_0000000140690780(void* pField); // 0x0000000140690780
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value); // 0x0000000140711F50
bool sub_00000001413CA3C0(void* pThis, ::google::protobuf::io::CodedInputStream* input);                       // 0x00000001413CA3C0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1413CA3C0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_00000001413CA3C0(this, input);
    }
};
void* sub_00000001413C4F50(void* pMessage); // 0x00000001413C4F50
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_00000001413CAAC0(void* pThis, ::google::protobuf::io::CodedInputStream* input); // 0x00000001413CAAC0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1413CAAC0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_00000001413CAAC0(this, input);
    }
};
void* sub_00000001413D1D50(void* pField); // 0x00000001413D1D50
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_00000001413CB260(void* pThis, ::google::protobuf::io::CodedInputStream* input); // 0x00000001413CB260
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1413CB260
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_00000001413CB260(this, input);
    }
};
void* sub_00000001413D1E40(void* pField); // 0x00000001413D1E40
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

// the string output stream's function table
extern const void* const g_00000001417708F0[]; // 0x00000001417708F0

typedef bool (*OutputNext_1413D2BF0)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_1413D2BF0)(void* pStream, int nCount);

struct StringOutput_1413D2BF0
{
    const void* const* pVtbl;
    void* pTarget;
};

// protobuf's CodedOutputStream, which collects the unknown fields into the message's string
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

struct Message_1413CBCB0
{
    const void* pVtbl; // 0x00
    void* pMetadata;   // 0x08
    char pad10[0x20];
    ::google::protobuf::uint32 _has_bits_[1]; // 0x30
    int _cached_size_;
    ::google::protobuf::RepeatedPtrField<::google::protobuf::string> field1_; // 0x38
    ::google::protobuf::string* field3_;                                      // 0x50
    ::google::protobuf::uint64 field5_;                                       // 0x58
    ::google::protobuf::uint64 field6_;                                       // 0x60
    ::google::protobuf::uint32 field4_;                                       // 0x68
    ::google::protobuf::uint32 field8_;                                       // 0x6C
    Msg_1413CA3C0* field7_;                                                   // 0x70
    ::google::protobuf::string* field9_;                                      // 0x78
    ::google::protobuf::uint32 field10_;                                      // 0x80
    ::google::protobuf::uint32 field11_;                                      // 0x84
    ::google::protobuf::RepeatedPtrField<Msg_1413CAAC0> field12_;             // 0x88
    ::google::protobuf::RepeatedPtrField<Msg_1413CB260> field13_;             // 0xA0
    ::google::protobuf::string* field14_;                                     // 0xB8
    ::google::protobuf::uint32 field15_;                                      // 0xC0

    inline ::google::protobuf::string* add_field1()
    {
        return sub_0000000140690780(&field1_);
    }
    inline int field1_size() const
    {
        return field1_.size();
    }
    inline const ::google::protobuf::string& field1(int index) const
    {
        return field1_.Get(index);
    }
    inline void set_has_field3()
    {
        _has_bits_[0] |= 0x00000002u;
    }
    inline ::google::protobuf::string* mutable_field3()
    {
        set_has_field3();
        if (field3_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited())
        {
            void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
            field3_ = pMemory == NULL ? NULL : new (pMemory)::google::protobuf::string;
        }
        return field3_;
    }
    inline const ::google::protobuf::string& field3() const
    {
        return *field3_;
    }
    inline void set_has_field4()
    {
        _has_bits_[0] |= 0x00000004u;
    }
    inline void set_has_field5()
    {
        _has_bits_[0] |= 0x00000008u;
    }
    inline void set_has_field6()
    {
        _has_bits_[0] |= 0x00000010u;
    }
    inline Msg_1413CA3C0* mutable_field7()
    {
        return static_cast<Msg_1413CA3C0*>(sub_00000001413C4F50(this));
    }
    inline void set_has_field8()
    {
        _has_bits_[0] |= 0x00000040u;
    }
    inline void set_has_field9()
    {
        _has_bits_[0] |= 0x00000080u;
    }
    inline ::google::protobuf::string* mutable_field9()
    {
        set_has_field9();
        if (field9_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited())
        {
            void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
            field9_ = pMemory == NULL ? NULL : new (pMemory)::google::protobuf::string;
        }
        return field9_;
    }
    inline const ::google::protobuf::string& field9() const
    {
        return *field9_;
    }
    inline void set_has_field10()
    {
        _has_bits_[0] |= 0x00000100u;
    }
    inline void set_has_field11()
    {
        _has_bits_[0] |= 0x00000200u;
    }
    inline Msg_1413CAAC0* add_field12()
    {
        return static_cast<Msg_1413CAAC0*>(sub_00000001413D1D50(&field12_));
    }
    inline Msg_1413CB260* add_field13()
    {
        return static_cast<Msg_1413CB260*>(sub_00000001413D1E40(&field13_));
    }
    inline void set_has_field14()
    {
        _has_bits_[0] |= 0x00001000u;
    }
    inline ::google::protobuf::string* mutable_field14()
    {
        set_has_field14();
        if (field14_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited())
        {
            void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
            field14_ = pMemory == NULL ? NULL : new (pMemory)::google::protobuf::string;
        }
        return field14_;
    }
    inline const ::google::protobuf::string& field14() const
    {
        return *field14_;
    }
    inline void set_has_field15()
    {
        _has_bits_[0] |= 0x00002000u;
    }
};

// 0x00000001413CBCB0
bool sub_00000001413CBCB0(Message_1413CBCB0* pThis, ::google::protobuf::io::CodedInputStream* input)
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
        // field 1 (rstring)
        case 1:
        {
            if (tag == 10)
            {
            parse_field1:
                DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                    input, pThis->add_field1()));
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(10))
                goto parse_field1;
            if (input->ExpectTag(26))
                goto parse_field3;
            break;
        }

        // field 3 (string)
        case 3:
        {
            if (tag == 26)
            {
            parse_field3:
                DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                    input, pThis->mutable_field3()));
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(32))
                goto parse_field4;
            break;
        }

        // field 4 (UInt32)
        case 4:
        {
            if (tag == 32)
            {
            parse_field4:
                DO_((sub_0000000140711F50(input, &pThis->field4_)));
                pThis->set_has_field4();
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(40))
                goto parse_field5;
            break;
        }

        // field 5 (UInt64)
        case 5:
        {
            if (tag == 40)
            {
            parse_field5:
                DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                      ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                    input, &pThis->field5_))));
                pThis->set_has_field5();
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(48))
                goto parse_field6;
            break;
        }

        // field 6 (UInt64)
        case 6:
        {
            if (tag == 48)
            {
            parse_field6:
                DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                      ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                    input, &pThis->field6_))));
                pThis->set_has_field6();
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(58))
                goto parse_field7;
            break;
        }

        // field 7 (msg)
        case 7:
        {
            if (tag == 58)
            {
            parse_field7:
                DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                    input, pThis->mutable_field7()));
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(64))
                goto parse_field8;
            break;
        }

        // field 8 (UInt32)
        case 8:
        {
            if (tag == 64)
            {
            parse_field8:
                DO_((sub_0000000140711F50(input, &pThis->field8_)));
                pThis->set_has_field8();
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(74))
                goto parse_field9;
            break;
        }

        // field 9 (string)
        case 9:
        {
            if (tag == 74)
            {
            parse_field9:
                DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                    input, pThis->mutable_field9()));
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(80))
                goto parse_field10;
            break;
        }

        // field 10 (UInt32)
        case 10:
        {
            if (tag == 80)
            {
            parse_field10:
                DO_((sub_0000000140711F50(input, &pThis->field10_)));
                pThis->set_has_field10();
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(88))
                goto parse_field11;
            break;
        }

        // field 11 (UInt32)
        case 11:
        {
            if (tag == 88)
            {
            parse_field11:
                DO_((sub_0000000140711F50(input, &pThis->field11_)));
                pThis->set_has_field11();
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(98))
                goto parse_field12;
            break;
        }

        // field 12 (msg)
        case 12:
        {
            if (tag == 98)
            {
            parse_field12:
                DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                    input, pThis->add_field12()));
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(98))
                goto parse_field12;
            if (input->ExpectTag(106))
                goto parse_field13;
            break;
        }

        // field 13 (msg)
        case 13:
        {
            if (tag == 106)
            {
            parse_field13:
                DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                    input, pThis->add_field13()));
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(106))
                goto parse_field13;
            if (input->ExpectTag(114))
                goto parse_field14;
            break;
        }

        // field 14 (string)
        case 14:
        {
            if (tag == 114)
            {
            parse_field14:
                DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                    input, pThis->mutable_field14()));
            }
            else
            {
                goto handle_unusual;
            }
            if (input->ExpectTag(120))
                goto parse_field15;
            break;
        }

        // field 15 (UInt32)
        case 15:
        {
            if (tag == 120)
            {
            parse_field15:
                DO_((sub_0000000140711F50(input, &pThis->field15_)));
                pThis->set_has_field15();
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
