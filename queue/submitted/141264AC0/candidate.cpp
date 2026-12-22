// iblis: std:c++17
// A protobuf 2.6 message's MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/message.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include <assert.h>

struct Msg_14118DE90;
bool sub_000000014118DE90(::google::protobuf::io::CodedInputStream* input, Msg_14118DE90* value);   // 0x000000014118DE90
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140C60AA0(void* pMessage);   // 0x0000000140C60AA0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1411AD4B0;
bool sub_00000001411AD4B0(::google::protobuf::io::CodedInputStream* input, Msg_1411AD4B0* value);   // 0x00000001411AD4B0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001411036F0(void* pMessage);   // 0x00000001411036F0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
void* sub_0000000141191AD0(void* pField);   // 0x0000000141191AD0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000141191DE0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint64>* values);   // 0x0000000141191DE0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014118F600(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint64>* values);   // 0x000000014118F600
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_141264AC0
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_14118DE90* field1_;   // 0x18
    Msg_1411AD4B0* field3_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Msg_14118DE90> field5_;   // 0x28
    ::google::protobuf::RepeatedField< ::google::protobuf::uint64> field6_;   // 0x40
    ::google::protobuf::uint32 field4_;   // 0x50

    inline Msg_14118DE90* mutable_field1() { return static_cast<Msg_14118DE90*>(sub_0000000140C60AA0(this)); }
    inline Msg_1411AD4B0* mutable_field3() { return static_cast<Msg_1411AD4B0*>(sub_00000001411036F0(this)); }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000004u; }
    inline Msg_14118DE90* add_field5() { return static_cast<Msg_14118DE90*>(sub_0000000141191AD0(&field5_)); }
};

// 0x0000000141264AC0
bool sub_0000000141264AC0(Message_141264AC0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
    ::google::protobuf::uint32 tag;
    for (;;) {
        ::std::pair< ::google::protobuf::uint32, bool> p;
        p = input->ReadTagWithCutoff(127);
        tag = p.first;
        if (!p.second) goto handle_unusual;
        switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
            // field 1 (msg)
            case 1: {
                if (tag == 10) {
                    DO_(sub_000000014118DE90(input, pThis->mutable_field1()));
                } else {
                    goto handle_unusual;
                }
                if (input->ExpectTag(26)) goto parse_field3;
                break;
            }

            // field 3 (msg)
            case 3: {
                if (tag == 26) {
                    parse_field3:
                    DO_(sub_00000001411AD4B0(input, pThis->mutable_field3()));
                } else {
                    goto handle_unusual;
                }
                if (input->ExpectTag(32)) goto parse_field4;
                break;
            }

            // field 4 (UInt32)
            case 4: {
                if (tag == 32) {
                    parse_field4:
                    DO_((sub_0000000140711F50(input, &pThis->field4_)));
                    pThis->set_has_field4();
                } else {
                    goto handle_unusual;
                }
                if (input->ExpectTag(42)) goto parse_field5;
                break;
            }

            // field 5 (msg)
            case 5: {
                if (tag == 42) {
                    parse_field5:
                    DO_(sub_000000014118DE90(input, pThis->add_field5()));
                } else {
                    goto handle_unusual;
                }
                if (input->ExpectTag(42)) goto parse_field5;
                if (input->ExpectTag(48)) goto parse_field6;
                break;
            }

            // field 6 (prim)
            case 6: {
                if (tag == 48) {
                    parse_field6:
                    DO_((sub_0000000141191DE0(1, 48, input, &pThis->field6_)));
                } else if (tag == 50) {
                    DO_((sub_000000014118F600(input, &pThis->field6_)));
                } else {
                    goto handle_unusual;
                }
                if (input->ExpectTag(48)) goto parse_field6;
                if (input->ExpectAtEnd()) goto success;
                break;
            }

            default: {
                handle_unusual:
                if (tag == 0 ||
                    ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
                    ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
                    goto success;
                }
                DO_(::google::protobuf::internal::WireFormat::SkipField(
                    input, tag, &pThis->_unknown_fields_));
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
