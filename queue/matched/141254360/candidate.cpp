// bgs::protocol::notification::v1::Subscription::MergePartialFromCodedStream, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace notification { namespace v1 { class Target; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::notification::v1::Target* RepeatedPtrField< ::bgs::protocol::notification::v1::Target>::Add();   // 0x0000000141255E60
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::notification::v1::Target>(io::CodedInputStream* input_arg, ::bgs::protocol::notification::v1::Target* value);   // 0x0000000141252240
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::Identity>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::Identity* value);   // 0x00000001411C22D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000141254360
bool bgs::protocol::notification::v1::Subscription::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.notification.v1.Subscription)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated .bgs.protocol.notification.v1.Target target = 1;
      case 1: {
        if (tag == 10) {
         parse_target:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_target()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_target;
        if (input->ExpectTag(18)) goto parse_subscriber;
        break;
      }

      // optional .bgs.protocol.account.v1.Identity subscriber = 2;
      case 2: {
        if (tag == 18) {
         parse_subscriber:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_subscriber()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_delivery_required;
        break;
      }

      // optional bool delivery_required = 3 [deprecated = true];
      case 3: {
        if (tag == 24) {
         parse_delivery_required:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &delivery_required_)));
          set_has_delivery_required();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.notification.v1.Subscription)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.notification.v1.Subscription)
  return false;
#undef DO_
}
