// bgs::protocol::config::RPCMeterConfig::MergePartialFromCodedStream, as protoc wrote it in rpc_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace config { class RPCMethodConfig; }}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::config::RPCMethodConfig* RepeatedPtrField< ::bgs::protocol::config::RPCMethodConfig>::Add();   // 0x0000000141269640
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/rpc_config.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/rpc_config.ltcg.h"

// 0x0000000141268A50
bool bgs::protocol::config::RPCMeterConfig::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.config.RPCMeterConfig)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated .bgs.protocol.config.RPCMethodConfig method = 1;
      case 1: {
        if (tag == 10) {
         parse_method:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_method()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_method;
        if (input->ExpectTag(16)) goto parse_income_per_second;
        break;
      }

      // optional uint32 income_per_second = 2 [default = 1];
      case 2: {
        if (tag == 16) {
         parse_income_per_second:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &income_per_second_)));
          set_has_income_per_second();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_initial_balance;
        break;
      }

      // optional uint32 initial_balance = 3;
      case 3: {
        if (tag == 24) {
         parse_initial_balance:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &initial_balance_)));
          set_has_initial_balance();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_cap_balance;
        break;
      }

      // optional uint32 cap_balance = 4;
      case 4: {
        if (tag == 32) {
         parse_cap_balance:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &cap_balance_)));
          set_has_cap_balance();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(45)) goto parse_startup_period;
        break;
      }

      // optional float startup_period = 5;
      case 5: {
        if (tag == 45) {
         parse_startup_period:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   float, ::google::protobuf::internal::WireFormatLite::TYPE_FLOAT>(
                 input, &startup_period_)));
          set_has_startup_period();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.config.RPCMeterConfig)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.config.RPCMeterConfig)
  return false;
#undef DO_
}
