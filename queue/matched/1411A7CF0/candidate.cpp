// bgs::protocol::channel::v2::ChannelMembershipState::MergePartialFromCodedStream, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace channel { namespace v2 { class ChannelDescription; }}}}
namespace bgs { namespace protocol { namespace channel { namespace v2 { class ChannelInvitation; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::channel::v2::ChannelDescription* RepeatedPtrField< ::bgs::protocol::channel::v2::ChannelDescription>::Add();   // 0x00000001411AE840
template <> ::bgs::protocol::channel::v2::ChannelInvitation* RepeatedPtrField< ::bgs::protocol::channel::v2::ChannelInvitation>::Add();   // 0x00000001411AE770
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::ChannelDescription>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::ChannelDescription* value);   // 0x00000001411ADED0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::ChannelInvitation>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::ChannelInvitation* value);   // 0x00000001411AD820

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411A7CF0
bool bgs::protocol::channel::v2::ChannelMembershipState::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.channel.v2.ChannelMembershipState)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated .bgs.protocol.channel.v2.ChannelDescription description = 1;
      case 1: {
        if (tag == 10) {
         parse_description:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_description()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_description;
        if (input->ExpectTag(18)) goto parse_invitation;
        break;
      }

      // repeated .bgs.protocol.channel.v2.ChannelInvitation invitation = 2;
      case 2: {
        if (tag == 18) {
         parse_invitation:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_invitation()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_invitation;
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.channel.v2.ChannelMembershipState)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.channel.v2.ChannelMembershipState)
  return false;
#undef DO_
}
