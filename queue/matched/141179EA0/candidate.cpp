// bgs::protocol::account::v1::AccountFieldOptions::MergePartialFromCodedStream, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/account_types.ltcg.h"

// 0x0000000141179EA0
bool bgs::protocol::account::v1::AccountFieldOptions::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.account.v1.AccountFieldOptions)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional bool all_fields = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &all_fields_)));
          set_has_all_fields();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field_account_level_info;
        break;
      }

      // optional bool field_account_level_info = 2;
      case 2: {
        if (tag == 16) {
         parse_field_account_level_info:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field_account_level_info_)));
          set_has_field_account_level_info();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field_privacy_info;
        break;
      }

      // optional bool field_privacy_info = 3;
      case 3: {
        if (tag == 24) {
         parse_field_privacy_info:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field_privacy_info_)));
          set_has_field_privacy_info();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_field_parental_control_info;
        break;
      }

      // optional bool field_parental_control_info = 4;
      case 4: {
        if (tag == 32) {
         parse_field_parental_control_info:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field_parental_control_info_)));
          set_has_field_parental_control_info();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_field_game_level_info;
        break;
      }

      // optional bool field_game_level_info = 6;
      case 6: {
        if (tag == 48) {
         parse_field_game_level_info:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field_game_level_info_)));
          set_has_field_game_level_info();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_field_game_status;
        break;
      }

      // optional bool field_game_status = 7;
      case 7: {
        if (tag == 56) {
         parse_field_game_status:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field_game_status_)));
          set_has_field_game_status();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_field_game_accounts;
        break;
      }

      // optional bool field_game_accounts = 8;
      case 8: {
        if (tag == 64) {
         parse_field_game_accounts:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field_game_accounts_)));
          set_has_field_game_accounts();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(72)) goto parse_field_security_status;
        break;
      }

      // optional bool field_security_status = 9;
      case 9: {
        if (tag == 72) {
         parse_field_security_status:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field_security_status_)));
          set_has_field_security_status();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.account.v1.AccountFieldOptions)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.account.v1.AccountFieldOptions)
  return false;
#undef DO_
}
