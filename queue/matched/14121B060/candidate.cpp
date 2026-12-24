// WireFormatLite::ReadMessageNoVirtual<bgs::protocol::account::v1::AccountPlatformRestrictionInfo>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_POP_LIMIT __forceinline
#define IBLIS_PLAIN
#define IBLIS_KEPT_AccountPlatformRestrictionInfo_squelched
#define IBLIS_KEPT_AccountPlatformRestrictionInfo_legal_country_feature_restrictions_applied
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::RestrictionStatus>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::RestrictionStatus* value);   // 0x0000000141191620

}  // namespace internal
}  // namespace protobuf
}  // namespace google

__forceinline bool bgs::protocol::account::v1::AccountPlatformRestrictionInfo::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.account.v1.AccountPlatformRestrictionInfo)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .bgs.protocol.account.v1.RestrictionStatus squelched = 2;
      case 2: {
        if (tag == 18) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_squelched()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_legal_country_feature_restrictions_applied;
        break;
      }

      // optional .bgs.protocol.account.v1.RestrictionStatus legal_country_feature_restrictions_applied = 3;
      case 3: {
        if (tag == 26) {
         parse_legal_country_feature_restrictions_applied:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_legal_country_feature_restrictions_applied()));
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.account.v1.AccountPlatformRestrictionInfo)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.account.v1.AccountPlatformRestrictionInfo)
  return false;
#undef DO_
}

namespace google {
namespace protobuf {
namespace internal {

// 0x000000014121B060
template <> bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountPlatformRestrictionInfo>(
    io::CodedInputStream* input, ::bgs::protocol::account::v1::AccountPlatformRestrictionInfo* value) {
  uint32 length;
  if (!input->ReadVarint32(&length)) return false;
  if (!input->IncrementRecursionDepth()) return false;
  io::CodedInputStream::Limit limit = input->PushLimit(length);
  if (!value->
      ::bgs::protocol::account::v1::AccountPlatformRestrictionInfo::MergePartialFromCodedStream(input))
    return false;
  // Make sure that parsing stopped when the limit was hit, not at an endgroup
  // tag.
  if (!input->ConsumedEntireMessage()) return false;
  input->PopLimit(limit);
  input->DecrementRecursionDepth();
  return true;
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
