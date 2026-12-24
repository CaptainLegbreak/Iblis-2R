// bgs::protocol::friends::v2::client::ReceivedInvitation::MergePartialFromCodedStream, as protoc wrote it in friends_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_ReceivedInvitation_inviter
#define IBLIS_KEPT_ReceivedInvitation_invitee
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace v2 { class Attribute; }}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::v2::Attribute* RepeatedPtrField< ::bgs::protocol::v2::Attribute>::Add();   // 0x0000000140C31730
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::v2::Attribute>(io::CodedInputStream* input_arg, ::bgs::protocol::v2::Attribute* value);   // 0x00000001411AC9B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::friends::v2::client::UserDescription>(io::CodedInputStream* input_arg, ::bgs::protocol::friends::v2::client::UserDescription* value);   // 0x00000001411D8770

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411D3F20
bool bgs::protocol::friends::v2::client::ReceivedInvitation::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.friends.v2.client.ReceivedInvitation)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint64 id = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &id_)));
          set_has_id();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_inviter;
        break;
      }

      // optional .bgs.protocol.friends.v2.client.UserDescription inviter = 2;
      case 2: {
        if (tag == 18) {
         parse_inviter:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_inviter()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_invitee;
        break;
      }

      // optional .bgs.protocol.friends.v2.client.UserDescription invitee = 3 [deprecated = true];
      case 3: {
        if (tag == 26) {
         parse_invitee:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_invitee()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_level;
        break;
      }

      // optional uint32 level = 4;
      case 4: {
        if (tag == 32) {
         parse_level:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &level_)));
          set_has_level();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(45)) goto parse_program;
        break;
      }

      // optional fixed32 program = 5;
      case 5: {
        if (tag == 45) {
         parse_program:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_FIXED32>(
                 input, &program_)));
          set_has_program();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_attributes;
        break;
      }

      // repeated .bgs.protocol.v2.Attribute attributes = 6;
      case 6: {
        if (tag == 50) {
         parse_attributes:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_attributes()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_attributes;
        if (input->ExpectTag(56)) goto parse_creation_time_s;
        break;
      }

      // optional uint64 creation_time_s = 7;
      case 7: {
        if (tag == 56) {
         parse_creation_time_s:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &creation_time_s_)));
          set_has_creation_time_s();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_expiration_time_s;
        break;
      }

      // optional uint64 expiration_time_s = 8;
      case 8: {
        if (tag == 64) {
         parse_expiration_time_s:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &expiration_time_s_)));
          set_has_expiration_time_s();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.friends.v2.client.ReceivedInvitation)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.friends.v2.client.ReceivedInvitation)
  return false;
#undef DO_
}
