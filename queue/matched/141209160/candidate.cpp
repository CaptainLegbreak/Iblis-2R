// bgs::protocol::SemanticVersion::MergePartialFromCodedStream, as protoc wrote it in semantic_version.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/semantic_version.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/semantic_version.ltcg.h"

// 0x0000000141209160
bool bgs::protocol::SemanticVersion::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.SemanticVersion)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 major_version = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &major_version_)));
          set_has_major_version();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_minor_version;
        break;
      }

      // optional uint32 minor_version = 2;
      case 2: {
        if (tag == 16) {
         parse_minor_version:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &minor_version_)));
          set_has_minor_version();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_patch_version;
        break;
      }

      // optional uint32 patch_version = 3;
      case 3: {
        if (tag == 24) {
         parse_patch_version:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &patch_version_)));
          set_has_patch_version();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_version_string;
        break;
      }

      // optional string version_string = 4;
      case 4: {
        if (tag == 34) {
         parse_version_string:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_version_string()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->version_string(), ::google::protobuf::internal::WireFormat::PARSE, "version_string"));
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.SemanticVersion)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.SemanticVersion)
  return false;
#undef DO_
}
