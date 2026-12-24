// non-original: internal linkage tells the compiler what link-time code generation knew, that no pointer reaches this global.
struct IAllocator;
static IAllocator* g_pAllocator;   // 0x0000000141E3F510
// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (written from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
// the varint and limit functions of coded_stream.cc are inlined at every sub-message here
#define inline __forceinline
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#undef inline
#include "google/protobuf/wire_format.h"

bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406A2250
// the oneof's message: all this needs is its virtual destructor
struct OneofMessage { virtual ~OneofMessage(); };
struct Msg_00000001411C7560;
struct Owner_00000001411C7560;
Msg_00000001411C7560* sub_00000001411C7560(Owner_00000001411C7560* pThis);   // 0x00000001411C7560
struct Message_141109970;
bool sub_0000000141109970(::google::protobuf::io::CodedInputStream* input, Message_141109970* value);   // 0x0000000141109970

struct Message_1411CA800
{
    const void* pVtbl;                                      // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];               // 0x10
    char unk0x14[0x4];
    union { ::google::protobuf::uint32 field1_; OneofMessage* field2_; } type_;// 0x18
    ::google::protobuf::uint32 _oneof_case_[1];             // 0x20
    enum TypeCase { kTypeNotSet = 0, kField1 = 1, kField2 = 2 };
    inline TypeCase type_case() const { return TypeCase(_oneof_case_[0]); }
    // the message's own clear of the oneof, inlined here
    __forceinline void clear_type() {
      switch (type_case()) {
        case kField2: {
          delete type_.field2_;
          break;
        }
        default: break;
      }
      _oneof_case_[0] = kTypeNotSet;
    }
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);
};

// the message's own parser, inlined below
__forceinline bool Message_1411CA800::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 field1 = 1;
      case 1: {
        if (tag == 8) {
          this->clear_type();
          DO_(sub_00000001406A2250(input, &this->type_.field1_));
          this->_oneof_case_[0] = Message_1411CA800::kField1;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional message field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_0000000141109970(input, reinterpret_cast<Message_141109970*>(sub_00000001411C7560(reinterpret_cast<Owner_00000001411C7560*>(this)))));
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
              input, tag, &this->_unknown_fields_));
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

// ::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual for this message
// 0x00000001411CA800
bool sub_00000001411CA800(::google::protobuf::io::CodedInputStream* input, Message_1411CA800* value)
{
  // WireFormatLite::ReadMessageNoVirtual, written out (the reader that this function is)
  ::google::protobuf::uint32 length;
  if (!input->ReadVarint32(&length)) return false;
  if (!input->IncrementRecursionDepth()) return false;
  ::google::protobuf::io::CodedInputStream::Limit limit = input->PushLimit(length);
  if (!value->MergePartialFromCodedStream(input)) return false;
  if (!input->ConsumedEntireMessage()) return false;
  input->PopLimit(limit);
  input->DecrementRecursionDepth();
  return true;
}
