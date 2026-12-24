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

struct Msg_141109970;
bool sub_0000000141109970(::google::protobuf::io::CodedInputStream* input, Msg_141109970* value);   // 0x0000000141109970
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140BE5690(void* pMessage);   // 0x0000000140BE5690
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141128DF0;
bool sub_0000000141128DF0(::google::protobuf::io::CodedInputStream* input, Msg_141128DF0* value);   // 0x0000000141128DF0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014107F330(void* pMessage);   // 0x000000014107F330
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406A2250
void* sub_000000014110D520(void* pField);   // 0x000000014110D520
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014110D830(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint64>* values);   // 0x000000014110D830
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014110B050(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint64>* values);   // 0x000000014110B050
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_1411E0120
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_141109970* field1_;   // 0x18
    Msg_141128DF0* field3_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Msg_141109970> field5_;   // 0x28
    ::google::protobuf::RepeatedField< ::google::protobuf::uint64> field6_;   // 0x40
    ::google::protobuf::uint32 field4_;   // 0x50

    inline Msg_141109970* mutable_field1() { return static_cast<Msg_141109970*>(sub_0000000140BE5690(this)); }
    inline Msg_141128DF0* mutable_field3() { return static_cast<Msg_141128DF0*>(sub_000000014107F330(this)); }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000004u; }
    inline Msg_141109970* add_field5() { return static_cast<Msg_141109970*>(sub_000000014110D520(&field5_)); }
};

// 0x00000001411E0120
bool sub_00000001411E0120(Message_1411E0120* pThis, ::google::protobuf::io::CodedInputStream* input)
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
                    DO_(sub_0000000141109970(input, pThis->mutable_field1()));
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
                    DO_(sub_0000000141128DF0(input, pThis->mutable_field3()));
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
                    DO_((sub_00000001406A2250(input, &pThis->field4_)));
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
                    DO_(sub_0000000141109970(input, pThis->add_field5()));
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
                    DO_((sub_000000014110D830(1, 48, input, &pThis->field6_)));
                } else if (tag == 50) {
                    DO_((sub_000000014110B050(input, &pThis->field6_)));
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
