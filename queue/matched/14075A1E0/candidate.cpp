// Blizzard::Telemetry::Fenway::Client::SkillState::MergePartialFromCodedStream, as protoc wrote it in common_skill_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace Blizzard { namespace Telemetry { namespace Fenway { namespace Client { class Skill; }}}}
namespace google {
namespace protobuf {
template <> ::Blizzard::Telemetry::Fenway::Client::Skill* RepeatedPtrField< ::Blizzard::Telemetry::Fenway::Client::Skill>::Add();   // 0x000000014075ADA0
}  // namespace protobuf
}  // namespace google

#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::Skill>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::Skill* value);   // 0x000000014075AA30

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x000000014075A1E0
bool Blizzard::Telemetry::Fenway::Client::SkillState::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.SkillState)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint64 skill_points_used = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &skill_points_used_)));
          set_has_skill_points_used();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_skill_points_available;
        break;
      }

      // optional uint64 skill_points_available = 2;
      case 2: {
        if (tag == 16) {
         parse_skill_points_available:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &skill_points_available_)));
          set_has_skill_points_available();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_skills;
        break;
      }

      // repeated .Blizzard.Telemetry.Fenway.Client.Skill skills = 3;
      case 3: {
        if (tag == 26) {
         parse_skills:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_skills()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_skills;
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.SkillState)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.SkillState)
  return false;
#undef DO_
}
