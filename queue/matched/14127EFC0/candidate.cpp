// bgs::protocol::session::v2::client::BillingState::MergePartialFromCodedStream, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_POP_LIMIT __forceinline
#define IBLIS_KEPT_BillingState_benefactor
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/session_types.ltcg.h"

// 0x000000014127EFC0
bool bgs::protocol::session::v2::client::BillingState::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.session.v2.client.BillingState)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .bgs.protocol.session.v2.client.BenefactorState benefactor = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_benefactor()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_billing_enabled;
        break;
      }

      // optional bool billing_enabled = 2;
      case 2: {
        if (tag == 16) {
         parse_billing_enabled:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &billing_enabled_)));
          set_has_billing_enabled();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_free_session;
        break;
      }

      // optional bool free_session = 3;
      case 3: {
        if (tag == 24) {
         parse_free_session:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &free_session_)));
          set_has_free_session();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_using_life_time_license;
        break;
      }

      // optional bool using_life_time_license = 4;
      case 4: {
        if (tag == 32) {
         parse_using_life_time_license:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &using_life_time_license_)));
          set_has_using_life_time_license();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_using_subscription;
        break;
      }

      // optional bool using_subscription = 5;
      case 5: {
        if (tag == 40) {
         parse_using_subscription:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &using_subscription_)));
          set_has_using_subscription();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_consumption_game_time;
        break;
      }

      // optional uint32 consumption_game_time = 6;
      case 6: {
        if (tag == 48) {
         parse_consumption_game_time:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &consumption_game_time_)));
          set_has_consumption_game_time();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_expire_time_ms;
        break;
      }

      // optional uint64 expire_time_ms = 7;
      case 7: {
        if (tag == 56) {
         parse_expire_time_ms:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &expire_time_ms_)));
          set_has_expire_time_ms();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.session.v2.client.BillingState)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.session.v2.client.BillingState)
  return false;
#undef DO_
}
