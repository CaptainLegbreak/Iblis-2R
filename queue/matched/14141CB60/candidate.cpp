// classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::MergePartialFromCodedStream, as protoc wrote it in limited_time_event_common.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace classic { namespace protocol { namespace common_client { namespace v1 { namespace limited_time_event { class LimitedTimeEventModifier; }}}}}
namespace google {
namespace protobuf {
template <> ::classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventModifier* RepeatedPtrField< ::classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventModifier>::Add();   // 0x000000014141E470
}  // namespace protobuf
}  // namespace google

#include "rpc_external/v1/limited_time_event_common.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "rpc_external/v1/limited_time_event_common.ltcg.h"

// 0x000000014141CB60
bool classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventStatus)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated .classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventModifier modifier = 1;
      case 1: {
        if (tag == 10) {
         parse_modifier:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_modifier()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_modifier;
        if (input->ExpectTag(16)) goto parse_end_epoch;
        break;
      }

      // optional uint64 end_epoch = 2;
      case 2: {
        if (tag == 16) {
         parse_end_epoch:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &end_epoch_)));
          set_has_end_epoch();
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
              input, tag, mutable_unknown_fields()));
        break;
      }
    }
  }
success:
  // @@protoc_insertion_point(parse_success:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventStatus)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventStatus)
  return false;
#undef DO_
}
