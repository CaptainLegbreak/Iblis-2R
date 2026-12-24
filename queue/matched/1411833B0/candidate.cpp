// bgs::protocol::account::v1::GameSessionInfo::MergePartialFromCodedStream, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_GameSessionInfo_location
#define IBLIS_KEPT_GameSessionInfo_igr_id
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameSessionLocation>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameSessionLocation* value);   // 0x000000014118FEA0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::IgrId>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::IgrId* value);   // 0x000000014118FFC0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411833B0
bool bgs::protocol::account::v1::GameSessionInfo::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.account.v1.GameSessionInfo)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 start_time = 3 [deprecated = true];
      case 3: {
        if (tag == 24) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &start_time_)));
          set_has_start_time();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_location;
        break;
      }

      // optional .bgs.protocol.account.v1.GameSessionLocation location = 4;
      case 4: {
        if (tag == 34) {
         parse_location:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_location()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_has_benefactor;
        break;
      }

      // optional bool has_benefactor = 5;
      case 5: {
        if (tag == 40) {
         parse_has_benefactor:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &has_benefactor_)));
          set_has_has_benefactor();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_is_using_igr;
        break;
      }

      // optional bool is_using_igr = 6;
      case 6: {
        if (tag == 48) {
         parse_is_using_igr:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &is_using_igr_)));
          set_has_is_using_igr();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_parental_controls_active;
        break;
      }

      // optional bool parental_controls_active = 7;
      case 7: {
        if (tag == 56) {
         parse_parental_controls_active:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &parental_controls_active_)));
          set_has_parental_controls_active();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_start_time_sec;
        break;
      }

      // optional uint64 start_time_sec = 8;
      case 8: {
        if (tag == 64) {
         parse_start_time_sec:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &start_time_sec_)));
          set_has_start_time_sec();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(74)) goto parse_igr_id;
        break;
      }

      // optional .bgs.protocol.account.v1.IgrId igr_id = 9;
      case 9: {
        if (tag == 74) {
         parse_igr_id:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_igr_id()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(85)) goto parse_platform_id;
        break;
      }

      // optional fixed32 platform_id = 10;
      case 10: {
        if (tag == 85) {
         parse_platform_id:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_FIXED32>(
                 input, &platform_id_)));
          set_has_platform_id();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(88)) goto parse_igr_paid;
        break;
      }

      // optional bool igr_paid = 11;
      case 11: {
        if (tag == 88) {
         parse_igr_paid:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &igr_paid_)));
          set_has_igr_paid();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.account.v1.GameSessionInfo)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.account.v1.GameSessionInfo)
  return false;
#undef DO_
}
