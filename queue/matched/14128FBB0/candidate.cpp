// bgs::protocol::BGSFieldOptions::MergePartialFromCodedStream, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_POP_LIMIT __forceinline
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/global_extensions/field_options.ltcg.h"

// the enum checks, inlined here by link-time code generation
namespace bgs {
namespace protocol {
__forceinline bool LogOption_IsValid(int value) {
  switch(value) {
    case 1:
    case 2:
      return true;
    default:
      return false;
  }
}
}
}

// 0x000000014128FBB0
bool bgs::protocol::BGSFieldOptions::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.BGSFieldOptions)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .bgs.protocol.LogOption log = 1;
      case 1: {
        if (tag == 8) {
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (::bgs::protocol::LogOption_IsValid(value)) {
            set_log(static_cast< ::bgs::protocol::LogOption >(value));
          } else {
            mutable_unknown_fields()->AddVarint(1, value);
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_shard_key;
        break;
      }

      // optional bool shard_key = 2;
      case 2: {
        if (tag == 16) {
         parse_shard_key:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &shard_key_)));
          set_has_shard_key();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_fanout_key;
        break;
      }

      // optional bool fanout_key = 3;
      case 3: {
        if (tag == 24) {
         parse_fanout_key:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &fanout_key_)));
          set_has_fanout_key();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_client_instance_key;
        break;
      }

      // optional bool client_instance_key = 4;
      case 4: {
        if (tag == 32) {
         parse_client_instance_key:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &client_instance_key_)));
          set_has_client_instance_key();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_realized_enum;
        break;
      }

      // optional string realized_enum = 5;
      case 5: {
        if (tag == 42) {
         parse_realized_enum:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_realized_enum()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->realized_enum(), ::google::protobuf::internal::WireFormat::PARSE, "realized_enum"));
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.BGSFieldOptions)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.BGSFieldOptions)
  return false;
#undef DO_
}
