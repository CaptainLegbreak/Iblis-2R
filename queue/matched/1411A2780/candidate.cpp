// bgs::protocol::channel::v2::FindChannelOptions::MergePartialFromCodedStream, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_KEPT_FindChannelOptions_type
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace v2 { class Attribute; }}}
namespace bgs { namespace protocol { namespace account { namespace v1 { class AccountId; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::v2::Attribute* RepeatedPtrField< ::bgs::protocol::v2::Attribute>::Add();   // 0x0000000140C31730
template <> ::bgs::protocol::account::v1::AccountId* RepeatedPtrField< ::bgs::protocol::account::v1::AccountId>::Add();   // 0x00000001411AE5D0
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::UniqueChannelType>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::UniqueChannelType* value);   // 0x00000001411ACDC0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::v2::Attribute>(io::CodedInputStream* input_arg, ::bgs::protocol::v2::Attribute* value);   // 0x00000001411AC9B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountId>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountId* value);   // 0x000000014118E2B0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411A2780
bool bgs::protocol::channel::v2::FindChannelOptions::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.channel.v2.FindChannelOptions)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .bgs.protocol.channel.v2.UniqueChannelType type = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_type()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_identity;
        break;
      }

      // optional string identity = 2;
      case 2: {
        if (tag == 18) {
         parse_identity:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_identity()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->identity(), ::google::protobuf::internal::WireFormat::PARSE, "identity"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(29)) goto parse_locale;
        break;
      }

      // optional fixed32 locale = 3;
      case 3: {
        if (tag == 29) {
         parse_locale:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_FIXED32>(
                 input, &locale_)));
          set_has_locale();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_search_attribute;
        break;
      }

      // repeated .bgs.protocol.v2.Attribute search_attribute = 4;
      case 4: {
        if (tag == 34) {
         parse_search_attribute:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_search_attribute()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_search_attribute;
        if (input->ExpectTag(50)) goto parse_reservation;
        break;
      }

      // repeated .bgs.protocol.account.v1.AccountId reservation = 6;
      case 6: {
        if (tag == 50) {
         parse_reservation:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_reservation()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_reservation;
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.channel.v2.FindChannelOptions)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.channel.v2.FindChannelOptions)
  return false;
#undef DO_
}
