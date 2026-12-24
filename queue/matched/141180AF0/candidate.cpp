// bgs::protocol::account::v1::GameLevelInfo::MergePartialFromCodedStream, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace account { namespace v1 { class AccountLicense; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::account::v1::AccountLicense* RepeatedPtrField< ::bgs::protocol::account::v1::AccountLicense>::Add();   // 0x0000000141191A20
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountLicense>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountLicense* value);   // 0x000000014118F770

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000141180AF0
bool bgs::protocol::account::v1::GameLevelInfo::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.account.v1.GameLevelInfo)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional bool is_trial = 4;
      case 4: {
        if (tag == 32) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &is_trial_)));
          set_has_is_trial();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_is_lifetime;
        break;
      }

      // optional bool is_lifetime = 5;
      case 5: {
        if (tag == 40) {
         parse_is_lifetime:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &is_lifetime_)));
          set_has_is_lifetime();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_is_restricted;
        break;
      }

      // optional bool is_restricted = 6;
      case 6: {
        if (tag == 48) {
         parse_is_restricted:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &is_restricted_)));
          set_has_is_restricted();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_is_beta;
        break;
      }

      // optional bool is_beta = 7;
      case 7: {
        if (tag == 56) {
         parse_is_beta:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &is_beta_)));
          set_has_is_beta();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_name;
        break;
      }

      // optional string name = 8;
      case 8: {
        if (tag == 66) {
         parse_name:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_name()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->name(), ::google::protobuf::internal::WireFormat::PARSE, "name"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(77)) goto parse_program;
        break;
      }

      // optional fixed32 program = 9;
      case 9: {
        if (tag == 77) {
         parse_program:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_FIXED32>(
                 input, &program_)));
          set_has_program();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_licenses;
        break;
      }

      // repeated .bgs.protocol.account.v1.AccountLicense licenses = 10;
      case 10: {
        if (tag == 82) {
         parse_licenses:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_licenses()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_licenses;
        if (input->ExpectTag(88)) goto parse_realm_permissions;
        break;
      }

      // optional uint32 realm_permissions = 11;
      case 11: {
        if (tag == 88) {
         parse_realm_permissions:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &realm_permissions_)));
          set_has_realm_permissions();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(96)) goto parse_last_logout_time_ms;
        break;
      }

      // optional uint64 last_logout_time_ms = 12 [deprecated = true];
      case 12: {
        if (tag == 96) {
         parse_last_logout_time_ms:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &last_logout_time_ms_)));
          set_has_last_logout_time_ms();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.account.v1.GameLevelInfo)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.account.v1.GameLevelInfo)
  return false;
#undef DO_
}
