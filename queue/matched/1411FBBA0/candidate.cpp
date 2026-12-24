// bgs::protocol::channel::v2::membership::ChannelAddedNotification::MergePartialFromCodedStream, as protoc wrote it in channel_membership_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_KEPT_ChannelAddedNotification_agent_id
#define IBLIS_KEPT_ChannelAddedNotification_subscriber_id
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/channel_membership_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountHandle* value);   // 0x000000014118DE90
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::ChannelDescription>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::ChannelDescription* value);   // 0x00000001411ADED0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411FBBA0
bool bgs::protocol::channel::v2::membership::ChannelAddedNotification::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.channel.v2.membership.ChannelAddedNotification)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .bgs.protocol.account.v1.GameAccountHandle agent_id = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_agent_id()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_subscriber_id;
        break;
      }

      // optional .bgs.protocol.account.v1.GameAccountHandle subscriber_id = 2;
      case 2: {
        if (tag == 18) {
         parse_subscriber_id:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_subscriber_id()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_membership;
        break;
      }

      // optional .bgs.protocol.channel.v2.ChannelDescription membership = 3;
      case 3: {
        if (tag == 26) {
         parse_membership:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_membership()));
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.channel.v2.membership.ChannelAddedNotification)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.channel.v2.membership.ChannelAddedNotification)
  return false;
#undef DO_
}
