// bgs::protocol::notification::v2::client::NotificationReceivedNotification::MergePartialFromCodedStream, as protoc wrote it in notification_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace notification { namespace v2 { namespace client { class Notification; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::notification::v2::client::Notification* RepeatedPtrField< ::bgs::protocol::notification::v2::client::Notification>::Add();   // 0x00000001412B7150
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/notification_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/notification_listener.ltcg.h"

// 0x00000001412B6B90
bool bgs::protocol::notification::v2::client::NotificationReceivedNotification::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.notification.v2.client.NotificationReceivedNotification)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated .bgs.protocol.notification.v2.client.Notification notifications = 1;
      case 1: {
        if (tag == 10) {
         parse_notifications:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_notifications()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_notifications;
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.notification.v2.client.NotificationReceivedNotification)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.notification.v2.client.NotificationReceivedNotification)
  return false;
#undef DO_
}
