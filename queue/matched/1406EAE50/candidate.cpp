// WireFormatLite::WriteMessageNoVirtualToArray<Blizzard::Telemetry::Fenway::Client::Skill>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_String
#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::Skill::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.Skill)
  // optional int32 skill_type = 1;
  if (has_skill_type()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(1, this->skill_type(), target);
  }

  // optional int64 skill_level = 2;
  if (has_skill_level()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt64ToArray(2, this->skill_level(), target);
  }

  // optional string skill_name = 3;
  if (has_skill_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->skill_name(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.Skill)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001406EAE50
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::Skill>(
    int field_number, const ::Blizzard::Telemetry::Fenway::Client::Skill& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::Blizzard::Telemetry::Fenway::Client::Skill::GetCachedSize(), target);
  return value.::Blizzard::Telemetry::Fenway::Client::Skill
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
