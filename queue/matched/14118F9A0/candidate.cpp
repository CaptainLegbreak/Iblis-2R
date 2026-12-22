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

bool sub_0000000141191DE0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint64>* values);   // 0x0000000141191DE0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014118F600(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint64>* values);   // 0x000000014118F600
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_14118F9A0
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint64> field1_;   // 0x18

    __forceinline bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);
};

__forceinline bool Message_14118F9A0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
  Message_14118F9A0* pThis = this;
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 1 (prim)
      case 1: {
        if (tag == 10) {
          DO_((sub_000000014118F600(input, &pThis->field1_)));
        } else if (tag == 8) {
          DO_((sub_0000000141191DE0(1, 10, input, &pThis->field1_)));
        } else {
          goto handle_unusual;
        }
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

// 0x000000014118F9A0
bool sub_000000014118F9A0(::google::protobuf::io::CodedInputStream* input, Message_14118F9A0* value)
{
  // WireFormatLite::ReadMessageNoVirtual
  ::google::protobuf::uint32 length;
  if (!input->ReadVarint32(&length)) return false;
  if (!input->IncrementRecursionDepth()) return false;
  ::google::protobuf::io::CodedInputStream::Limit limit = input->PushLimit(length);
  if (!value->Message_14118F9A0::MergePartialFromCodedStream(input)) return false;
  if (!input->ConsumedEntireMessage()) return false;
  input->PopLimit(limit);
  input->DecrementRecursionDepth();
  return true;
}
