// A protobuf 2.6 message's MergePartialFromCodedStream (in its ReadMessageNoVirtual) as protoc 2.6.1 writes it (drafted from the tags, readers
// and accessors the original uses).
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

struct Msg_141211270;
bool sub_0000000141211270(::google::protobuf::io::CodedInputStream* input, Msg_141211270* value);   // 0x0000000141211270
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141208DD0(void* pMessage);   // 0x0000000141208DD0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014110D830(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint64>* values);   // 0x000000014110D830
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014110B050(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint64>* values);   // 0x000000014110B050
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_141210170
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_141211270* field1_;   // 0x18
    ::google::protobuf::RepeatedField< ::google::protobuf::uint64> field2_;   // 0x20

    inline Msg_141211270* mutable_field1() { return static_cast<Msg_141211270*>(sub_0000000141208DD0(this)); }
    __forceinline bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);
};

__forceinline bool Message_141210170::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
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
                    DO_(sub_0000000141211270(input, (this)->mutable_field1()));
                } else {
                    goto handle_unusual;
                }
                if (input->ExpectTag(16)) goto parse_field2;
                break;
            }

            // field 2 (prim)
            case 2: {
                if (tag == 16) {
                    parse_field2:
                    DO_((sub_000000014110D830(1, 16, input, &(this)->field2_)));
                } else if (tag == 18) {
                    DO_((sub_000000014110B050(input, &(this)->field2_)));
                } else {
                    goto handle_unusual;
                }
                if (input->ExpectTag(16)) goto parse_field2;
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

// 0x0000000141210170
bool sub_0000000141210170(::google::protobuf::io::CodedInputStream* input, Message_141210170* value)
{
  // WireFormatLite::ReadMessageNoVirtual
  ::google::protobuf::uint32 length;
  if (!input->ReadVarint32(&length)) return false;
  if (!input->IncrementRecursionDepth()) return false;
  ::google::protobuf::io::CodedInputStream::Limit limit = input->PushLimit(length);
  if (!value->Message_141210170::MergePartialFromCodedStream(input)) return false;
  if (!input->ConsumedEntireMessage()) return false;
  input->PopLimit(limit);
  input->DecrementRecursionDepth();
  return true;
}
