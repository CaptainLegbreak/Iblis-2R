// Reads a bgs::protocol::FloatFieldRestriction, its limits and its list of floats, the way protobuf 2.6 reads a message inside another:
// ReadMessageNoVirtual with the message's own MergePartialFromCodedStream, as protoc writes it, inlined.
#define IBLIS_NAMED_VARINT
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/message.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include <assert.h>

namespace bgs { namespace protocol { struct FloatRange; } }
bool sub_00000001412114D0(::google::protobuf::io::CodedInputStream* input, bgs::protocol::FloatRange* value);   // 0x00000001412114D0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014120FBD0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField<float>* values);   // 0x000000014120FBD0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014120FE70(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField<float>* values);   // 0x000000014120FE70
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

namespace bgs { namespace protocol {
struct FloatFieldRestriction
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    bgs::protocol::FloatRange* limits_;   // 0x18
    ::google::protobuf::RepeatedField<float> in_;   // 0x20

    FloatRange* mutable_limits();   // 0x00000001412094A0
    __forceinline bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);
};
} }

__forceinline bool bgs::protocol::FloatFieldRestriction::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{

#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
    ::google::protobuf::uint32 tag;
    for (;;) {
        ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
        tag = p.first;
        if (!p.second) goto handle_unusual;
        switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
            // field 1 (msg)
            case 1: {
                if (tag == 10) {
                    DO_(sub_00000001412114D0(input, (this)->mutable_limits()));
                } else {
                    goto handle_unusual;
                }
                if (input->ExpectTag(21)) goto parse_field2;
                break;
            }

            // field 2 (prim)
            case 2: {
                if (tag == 21) {
                    parse_field2:
                    DO_((sub_000000014120FBD0(1, 21, input, &(this)->in_)));
                } else if (tag == 18) {
                    DO_((sub_000000014120FE70(input, &(this)->in_)));
                } else {
                    goto handle_unusual;
                }
                if (input->ExpectTag(21)) goto parse_field2;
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
                    input, tag, &(this)->_unknown_fields_));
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

// 0x00000001412103B0
bool sub_00000001412103B0(::google::protobuf::io::CodedInputStream* input, bgs::protocol::FloatFieldRestriction* value)
{
  // WireFormatLite::ReadMessageNoVirtual
  ::google::protobuf::uint32 length;
  if (!input->ReadVarint32(&length)) return false;
  if (!input->IncrementRecursionDepth()) return false;
  ::google::protobuf::io::CodedInputStream::Limit limit = input->PushLimit(length);
  if (!value->FloatFieldRestriction::MergePartialFromCodedStream(input)) return false;
  if (!input->ConsumedEntireMessage()) return false;
  input->PopLimit(limit);
  input->DecrementRecursionDepth();
  return true;
}
